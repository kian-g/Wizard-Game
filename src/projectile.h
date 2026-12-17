#pragma once

#include <stdbool.h>

#include "tilemap.h"
#include "util/vec2.h"

typedef struct {
	Vec2  position;
	Vec2  dir;
	int	  speed;
	float lifespan;
	float time_alive;
	bool  should_die;
	bool  is_active;
	int	  next_free; // Only used when is_active is false
} Projectile;

void projectile_update(Projectile* projectile, TileMap* map, float dt);