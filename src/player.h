#pragma once

#include <SDL3/SDL.h>

#include "input.h"
#include "projectile.h"
#include "projectile_pool.h"
#include "tilemap.h"
#include "util/vec2.h"

typedef struct {
	Vec2				position;
	Vec2				velocity_vector;
	float				speed;
	SDL_Texture*		texture;
	ProjectilePool*		projectile_pool;
	TileMap*			tilemap;
	ProjectileModifiers projectile_modifiers;
} Player;

void player_init(Player*		 player,
				 ProjectilePool* projectile_pool,
				 Vec2			 spawn_position,
				 SDL_Renderer*	 renderer,
				 TileMap*		 map);
void player_update(Player* player, const InputState* input, float dt);
void player_destroy(Player* player);
