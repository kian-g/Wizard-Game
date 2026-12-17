#pragma once

#include "projectile.h"
#include "util/vec2.h"

typedef struct {
	Projectile items[100];
	int		   free_head;
	float	   shoot_cooldown;
	float	   current_cooldown;
	bool	   can_shoot;
} ProjectilePool;

void		projectile_pool_initialize(ProjectilePool* pool);
Projectile* projectile_pool_spawn(ProjectilePool* pool, Vec2 position, Vec2 direction);
void		projectile_pool_despawn(ProjectilePool* pool, Projectile* p);
void		projectile_pool_update(ProjectilePool* projectile_pool, TileMap* map, float dt);
