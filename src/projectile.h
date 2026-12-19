#pragma once

#include <stdbool.h>

#include "collision.h"
#include "enemy_pool.h"
#include "tilemap.h"
#include "util/vec2.h"

// Modifier bitmask
typedef enum {
	MOD_NONE	 = 0,
	MOD_LIFESPAN = 1u << 0,
	MOD_SPEED	 = 1u << 1,
	MOD_HOMING	 = 1u << 2,
} ProjectileModifierFlag;

typedef struct {
	uint32_t has_flags;

	float lifespan_adjustment;
	float speed_adjustment;
} ProjectileModifiers;

typedef union {
	float f;
	int	  i;
	bool  b;
} ProjectileModifierValue;

typedef struct {
	Vec2		 position;
	Collider	 collider; // Local to position.
	Vec2		 dir;
	SDL_Texture* texture;
	int			 speed;
	float		 lifespan;
	float		 time_alive;
	bool		 should_die;
	bool		 is_active;
	int			 next_free; // Only used when is_active is false
	bool		 is_homing;
} Projectile;

Collider projectile_collider_at(const Projectile* projectile, Vec2 position);
void	 projectile_update(Projectile* projectile, TileMap* map, EnemyPool* enemy_pool, float dt);
void	 projectile_apply_modifiers(Projectile* projectile, const ProjectileModifiers* mods);
void	 projectile_add_modifier(ProjectileModifiers*	 mods,
								 ProjectileModifierFlag	 flag,
								 ProjectileModifierValue value);
void	 projectile_remove_modifier(ProjectileModifiers* mods, ProjectileModifierFlag flag);