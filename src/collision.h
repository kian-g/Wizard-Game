#pragma once

#include <SDL3/SDL_rect.h>

#include "tilemap.h"

typedef enum {
	COLLIDER_NONE = 0,
	COLLIDER_RECT,
	COLLIDER_CIRCLE,
} ColliderShape;

typedef struct {
	Vec2  center;
	float radius;
} ColliderCircle;

typedef struct {
	ColliderShape shape;
	union {
		SDL_FRect	   rect;
		ColliderCircle circle;
	};
} Collider;

// Can be defined in local or world coordinates.
Collider collider_rect(SDL_FRect rect);
// Can be defined in local or world coordinates.
Collider collider_circle(Vec2 center, float radius);
// Can be defined in local or world coordinates.
Collider collider_translated(Collider collider, Vec2 offset);

// Collision checks expect world coordinates.
bool collider_intersects(Collider a, Collider b);
// Collision checks expect world coordinates.
bool collider_hits_tilemap(Collider collider, const TileMap* map);
