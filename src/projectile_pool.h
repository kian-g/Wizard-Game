#pragma once

#include "projectile.h"
#include "util/vec2.h"

typedef struct {
	Projectile	 items[100];
	int			 free_head;
	float		 shoot_cooldown;
	float		 current_cooldown;
	bool		 can_shoot;
	SDL_Texture* shared_texture;
	int			 projectile_bounding_width;
	int			 projectile_bounding_height;
} ProjectilePool;

void		projectile_pool_initialize(SDL_Renderer* rendeer, ProjectilePool* pool);
void		projectile_init(ProjectilePool* pool, Projectile* p);
Projectile* projectile_pool_spawn(ProjectilePool* pool, Vec2 position, Vec2 direction);
void		projectile_pool_despawn(ProjectilePool* pool, Projectile* p);
void		projectile_pool_update(ProjectilePool* projectile_pool, TileMap* map, float dt);
