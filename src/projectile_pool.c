#include "projectile_pool.h"

#include <SDL3_image/SDL_image.h>
#include <stddef.h>

#include "game_settings.h"
#include "projectile.h"
#include "tilemap.h"
#include "util/ansi_colors.h"

void projectile_pool_initialize(SDL_Renderer* renderer, ProjectilePool* pool) {
	pool->free_head		   = 0;
	pool->shoot_cooldown   = PROJECTILE_POOL_SHOOT_COOLDOWN;
	pool->current_cooldown = 0.0f;
	pool->can_shoot		   = true;

	pool->shared_texture = IMG_LoadTexture(renderer, PROJECTILE_TEXTURE_PATH);

	if (!pool->shared_texture) {
		LOG_ERR("Failed to load projectile texture");
		pool->projectile_bounding_width	 = 0.0f;
		pool->projectile_bounding_height = 0.0f;
		return;
	}

	pool->projectile_bounding_width	 = pool->shared_texture->w;
	pool->projectile_bounding_height = pool->shared_texture->h;

	for (int i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {
		pool->items[i].is_active = false;
		pool->items[i].speed	 = 80;
		pool->items[i].next_free = (i + 1 < 100) ? (i + 1) : -1; // : INVALID_INDEX
	}
}

void projectile_init(ProjectilePool* pool, Projectile* p) {
	p->texture		   = pool->shared_texture;
	p->bounding_width  = pool->projectile_bounding_width;
	p->bounding_height = pool->projectile_bounding_height;
}

void projectile_pool_update(ProjectilePool* projectile_pool, TileMap* map, float dt) {
	if (projectile_pool->current_cooldown > 0) {
		projectile_pool->current_cooldown -= dt;
	}

	if (projectile_pool->current_cooldown <= 0) {
		projectile_pool->current_cooldown = 0;
		projectile_pool->can_shoot		  = true;
	}

	for (size_t i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {

		Projectile* p = &projectile_pool->items[i];
		if (!p->is_active) {
			continue;
		}

		projectile_update(p, map, dt);

		if (p->should_die) {
			projectile_pool_despawn(projectile_pool, p);
		}
	}
}

Projectile* projectile_pool_spawn(ProjectilePool* pool, Vec2 position, Vec2 direction) {
	if (pool->free_head == -1) {
		LOG_WARN("Bullet pool is full");
		return NULL;
	}

	pool->current_cooldown = pool->shoot_cooldown;
	pool->can_shoot		   = false;

	int			idx = pool->free_head;
	Projectile* p	= &pool->items[idx];
	pool->free_head = p->next_free;

	*p = (Projectile){.position	 = position,
					  .dir		 = direction,
					  .speed	 = PROJECTILE_SPEED,
					  .lifespan	 = PROJECTILE_LIFESPAN,
					  .is_active = true};

	return p;
}

void projectile_pool_despawn(ProjectilePool* pool, Projectile* p) {
	if (!p || !p->is_active) {
		LOG_WARN("Attempted to despawn inactive or NULL projectile");
		return;
	}

	p->is_active	= false;
	int idx			= (int)(p - pool->items);
	p->next_free	= pool->free_head;
	pool->free_head = idx;
}
