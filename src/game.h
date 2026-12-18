#pragma once

#include <SDL3/SDL_render.h>
#include <stdbool.h>

#include "enemy_pool.h"
#include "input.h"
#include "player.h"
#include "projectile_pool.h"
#include "tilemap.h"

typedef struct {
	ProjectilePool projectile_pool;
	TileMap*	   tilemap;
	Player		   player;
	EnemyPool	   enemy_pool;
} Game;

bool game_init(Game* game, SDL_Renderer* renderer);
void game_update(Game* game, const InputState* input, float dt);
void game_render(Game* game, SDL_Renderer* renderer);
void game_destroy(Game* game);
