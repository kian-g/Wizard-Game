#include "enemy_pool.h"

#include <SDL3_image/SDL_image.h>

#include "util/ansi_colors.h"

bool enemy_pool_initialize(SDL_Renderer* renderer, EnemyPool* pool) {
	if (!renderer || !pool) {
		LOG_ERR("enemy_pool_initialize: null argument");
		return false;
	}

	SDL_zero(*pool);
	pool->shared_texture = IMG_LoadTexture(renderer, "./assets/enemy.png");
	if (!pool->shared_texture) {
		LOG_ERR("Failed to load enemy texture: %s", SDL_GetError());
		return false;
	}

	return true;
}

Enemy* enemy_pool_spawn(EnemyPool* pool, Vec2 spawn_position) {
	if (!pool) {
		return NULL;
	}

	for (size_t i = 0; i < ENEMY_POOL_MAX_ENEMIES; i++) {
		Enemy* e = &pool->items[i];
		if (!e->is_active) {
			e->is_active	  = true;
			e->position		  = spawn_position;
			e->collider		  = collider_rect((SDL_FRect){0, 0, 16, 16});
			e->speed		  = 10.0f;
			e->texture		  = pool->shared_texture;
			e->max_health	  = 3.0f;
			e->current_health = e->max_health;
			pool->active_count++;
			return e;
		}
	}

	LOG_WARN("EnemyPool full (%d)", ENEMY_POOL_MAX_ENEMIES);
	return NULL;
}

void enemy_pool_despawn(EnemyPool* pool, Enemy* enemy) {
	if (!pool || !enemy || !enemy->is_active) {
		return;
	}

	enemy->is_active	  = false;
	enemy->current_health = 0.0f;
	enemy->texture		  = NULL;
	if (pool->active_count > 0) {
		pool->active_count--;
	}
}

void enemy_pool_update(EnemyPool* pool, float dt) {
	if (!pool) {
		return;
	}

	for (size_t i = 0; i < ENEMY_POOL_MAX_ENEMIES; i++) {
		Enemy* e = &pool->items[i];
		if (!e->is_active) {
			continue;
		}

		if (e->current_health <= 0.0f) {
			enemy_pool_despawn(pool, e);
			continue;
		}

		enemy_update(e); // pass dt once enemy movement uses it
	}
}

void enemy_pool_render(const EnemyPool* pool, SDL_Renderer* renderer) {
	if (!pool || !renderer) {
		return;
	}

	for (size_t i = 0; i < ENEMY_POOL_MAX_ENEMIES; i++) {
		const Enemy* e = &pool->items[i];
		if (!e->is_active || !e->texture) {
			continue;
		}

		SDL_FRect dst = {e->position.x, e->position.y, e->texture->w, e->texture->h};
		SDL_RenderTexture(renderer, e->texture, NULL, &dst);
	}
}

void enemy_pool_destroy(EnemyPool* pool) {
	if (!pool) {
		return;
	}

	if (pool->shared_texture) {
		SDL_DestroyTexture(pool->shared_texture);
		pool->shared_texture = NULL;
	}
	SDL_zero(*pool);
}