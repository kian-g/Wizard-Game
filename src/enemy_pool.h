#pragma once

#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stddef.h>

#include "enemy.h"
#include "util/vec2.h"

#define ENEMY_POOL_MAX_ENEMIES 64

typedef struct {
	Enemy		 items[ENEMY_POOL_MAX_ENEMIES];
	SDL_Texture* shared_texture;
	size_t		 active_count;
} EnemyPool;

bool   enemy_pool_initialize(SDL_Renderer* renderer, EnemyPool* pool);
Enemy* enemy_pool_spawn(EnemyPool* pool, Vec2 spawn_position);
void   enemy_pool_despawn(EnemyPool* pool, Enemy* enemy);
void   enemy_pool_update(EnemyPool* pool, float dt);
void   enemy_pool_render(const EnemyPool* pool, SDL_Renderer* renderer);
void   enemy_pool_destroy(EnemyPool* pool);