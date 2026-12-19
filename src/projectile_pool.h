#pragma once

#include "game_settings.h"
#include "projectile.h"
#include "util/vec2.h"

typedef struct {
	Projectile	 items[PROJECTILE_POOL_MAX_PROJECTILES];
	int			 free_head;
	float		 shoot_cooldown;
	float		 current_cooldown;
	bool		 can_shoot;
	SDL_Texture* shared_texture;
} ProjectilePool;

void		projectile_pool_initialize(SDL_Renderer* renderer, ProjectilePool* pool);
Projectile* projectile_pool_spawn(ProjectilePool* pool, Vec2 position, Vec2 direction);
void		projectile_pool_despawn(ProjectilePool* pool, Projectile* p);
void		projectile_pool_update(ProjectilePool* projectile_pool,
								   EnemyPool*	   enemy_pool,
								   TileMap*		   map,
								   float		   dt);
