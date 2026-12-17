#include "collision.h"

#include <math.h>

#include "game_settings.h"

bool collision_rect_hits_tilemap(const TileMap* map, SDL_FRect rect) {
	if (!map || !map->collision_layer) {
		return true;
	}

	double right  = (double)rect.x + rect.w;
	double bottom = (double)rect.y + rect.h;
	if (!(rect.x >= 0 && rect.y >= 0 && right > rect.x && bottom > rect.y &&
		  right <= (double)map->cols * TILE_WIDTH && bottom <= (double)map->rows * TILE_HEIGHT)) {
		return true;
	}

	int first_col = tilemap_world_to_col(rect.x);
	int first_row = tilemap_world_to_row(rect.y);

	int end_col = (int)ceil(right / TILE_WIDTH);
	int end_row = (int)ceil(bottom / TILE_HEIGHT);

	for (int row = first_row; row < end_row; row++) {
		for (int col = first_col; col < end_col; col++) {
			if (tilemap_is_solid(map, row, col)) {
				return true;
			}
		}
	}

	return false;
}
