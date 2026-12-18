#include "collision.h"

#include <math.h>

#include "game_settings.h"

typedef struct {
	double left;
	double top;
	double right;
	double bottom;
} Bounds;

Collider collider_rect(SDL_FRect rect) {
	return (Collider){.shape = COLLIDER_RECT, .rect = rect};
}

Collider collider_circle(Vec2 center, float radius) {
	return (Collider){.shape = COLLIDER_CIRCLE, .circle = {center, radius}};
}

Collider collider_translated(Collider collider, Vec2 offset) {
	switch (collider.shape) {
		case COLLIDER_RECT:
			collider.rect.x += offset.x;
			collider.rect.y += offset.y;
			break;
		case COLLIDER_CIRCLE:
			collider.circle.center = vec2_add(collider.circle.center, offset);
			break;
		default:
			break;
	}
	return collider;
}

static bool collider_bounds(Collider collider, Bounds* bounds) {
	switch (collider.shape) {
		case COLLIDER_RECT: {
			SDL_FRect rect = collider.rect;
			*bounds = (Bounds){rect.x, rect.y, (double)rect.x + rect.w, (double)rect.y + rect.h};
			break;
		}
		case COLLIDER_CIRCLE: {
			double x = collider.circle.center.x;
			double y = collider.circle.center.y;
			double r = collider.circle.radius;
			*bounds	 = (Bounds){x - r, y - r, x + r, y + r};
			break;
		}
		default:
			return false;
	}

	return isfinite(bounds->left) && isfinite(bounds->top) && isfinite(bounds->right) &&
		   isfinite(bounds->bottom) && bounds->left < bounds->right && bounds->top < bounds->bottom;
}

static bool circle_intersects_rect(ColliderCircle circle, Bounds rect) {
	double closest_x = fmin(fmax(circle.center.x, rect.left), rect.right);
	double closest_y = fmin(fmax(circle.center.y, rect.top), rect.bottom);
	double dx		 = circle.center.x - closest_x;
	double dy		 = circle.center.y - closest_y;
	double r		 = circle.radius;
	return dx * dx + dy * dy < r * r;
}

bool collider_intersects(Collider a, Collider b) {
	Bounds a_bounds;
	Bounds b_bounds;
	if (!collider_bounds(a, &a_bounds) || !collider_bounds(b, &b_bounds) ||
		a_bounds.right <= b_bounds.left || b_bounds.right <= a_bounds.left ||
		a_bounds.bottom <= b_bounds.top || b_bounds.bottom <= a_bounds.top) {
		return false;
	}

	if (a.shape == COLLIDER_CIRCLE && b.shape == COLLIDER_CIRCLE) {
		double dx = (double)a.circle.center.x - b.circle.center.x;
		double dy = (double)a.circle.center.y - b.circle.center.y;
		double r  = (double)a.circle.radius + b.circle.radius;
		return dx * dx + dy * dy < r * r;
	}
	if (a.shape == COLLIDER_CIRCLE) {
		return circle_intersects_rect(a.circle, b_bounds);
	}
	if (b.shape == COLLIDER_CIRCLE) {
		return circle_intersects_rect(b.circle, a_bounds);
	}

	return true; // The two rectangles' bounds overlap.
}

bool collider_hits_tilemap(Collider collider, const TileMap* map) {
	Bounds bounds;
	if (!map || !map->collision_layer || !collider_bounds(collider, &bounds) || bounds.left < 0 ||
		bounds.top < 0 || bounds.right > (double)map->cols * TILE_WIDTH ||
		bounds.bottom > (double)map->rows * TILE_HEIGHT) {
		return true;
	}

	int first_col = (int)floor(bounds.left / TILE_WIDTH);
	int first_row = (int)floor(bounds.top / TILE_HEIGHT);
	int end_col	  = (int)ceil(bounds.right / TILE_WIDTH);
	int end_row	  = (int)ceil(bounds.bottom / TILE_HEIGHT);

	for (int row = first_row; row < end_row; row++) {
		for (int col = first_col; col < end_col; col++) {
			if (!tilemap_is_solid(map, row, col)) {
				continue;
			}
			if (collider.shape == COLLIDER_RECT) {
				return true;
			}

			double left = (double)col * TILE_WIDTH;
			double top	= (double)row * TILE_HEIGHT;
			Bounds tile = {left, top, left + TILE_WIDTH, top + TILE_HEIGHT};
			if (circle_intersects_rect(collider.circle, tile)) {
				return true;
			}
		}
	}

	return false;
}
