#include "projectile.h"

#include <SDL3_image/SDL_image.h>
#include <math.h>

#include "collision.h"
#include "enemy.h"
#include "enemy_pool.h"
#include "game_settings.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

Collider projectile_collider_at(const Projectile* projectile, Vec2 position) {
	return collider_translated(projectile->collider, position);
}

void projectile_update(Projectile* projectile, TileMap* map, EnemyPool* enemy_pool, float dt) {
	if (!projectile) {
		LOG_ERR("projectile is NULL");
		return;
	}

	projectile->time_alive += dt;
	if (projectile->time_alive >= projectile->lifespan) {
		projectile->should_die = true;
	}

	if (projectile->is_homing) {
		Vec2  closest_enemy_pos = (Vec2){-100000, -100000};
		float closest_dist		= 10000000.0f;
		bool  found_enemy		= false;

		for (int i = 0; i < ENEMY_POOL_MAX_ENEMIES; i++) {
			Enemy enemy = enemy_pool->items[i];
			if (enemy.is_active == false) {
				continue;
			}

			found_enemy = true;

			float dist = vec2_distance_to(&projectile->position, &enemy.position);
			if (dist < closest_dist) {
				closest_dist	  = dist;
				closest_enemy_pos = enemy.position;
			}
		}

		Vec2 to_enemy = vec2_sub(closest_enemy_pos, projectile->position);
		if (found_enemy && (to_enemy.x != 0.0f || to_enemy.y != 0.0f)) {
			float heading = atan2f(projectile->dir.y, projectile->dir.x);
			float target  = atan2f(to_enemy.y, to_enemy.x);
			float delta	  = target - heading;
			delta		  = atan2f(sinf(delta), cosf(delta));

			float max_turn = MOD_HOMING_STRENGTH * dt;
			heading += fmaxf(-max_turn, fminf(delta, max_turn));
			projectile->dir = (Vec2){cosf(heading), sinf(heading)};
		}
	}

	Vec2 desired_position =
		vec2_add(projectile->position, vec2_scalar_mult(projectile->dir, projectile->speed * dt));

	if (collider_hits_tilemap(projectile_collider_at(projectile, desired_position), map)) {
		projectile->should_die = true;
	}

	projectile->position = desired_position;
}

void projectile_apply_modifiers(Projectile* projectile, const ProjectileModifiers* mods) {
	if (!mods || mods->has_flags == MOD_NONE) {
		return;
	}

	if (mods->has_flags & MOD_LIFESPAN) {
		projectile->lifespan += mods->lifespan_adjustment;
	}

	if (mods->has_flags & MOD_SPEED) {
		projectile->speed += mods->speed_adjustment;
	}

	if (mods->has_flags & MOD_HOMING) {
		projectile->is_homing = true;
	}
}

void projectile_add_modifier(ProjectileModifiers*	 mods,
							 ProjectileModifierFlag	 flag,
							 ProjectileModifierValue val) {
	if (!mods) {
		return;
	}

	switch (flag) {
		case MOD_LIFESPAN:
			mods->lifespan_adjustment = val.f;
			mods->has_flags |= MOD_LIFESPAN;
			break;

		case MOD_SPEED:
			mods->speed_adjustment = val.f;
			mods->has_flags |= MOD_SPEED;
			break;

		case MOD_HOMING:
			mods->has_flags |= MOD_HOMING;
			break;

		case MOD_NONE:
		default:
			break;
	}
}

void projectile_remove_modifier(ProjectileModifiers* mods, ProjectileModifierFlag flag) {
	if (!mods) {
		return;
	}

	switch (flag) {
		case MOD_LIFESPAN:
			mods->lifespan_adjustment = 0.0f;
			mods->has_flags &= ~MOD_LIFESPAN;
			break;

		case MOD_SPEED:
			mods->speed_adjustment = 0.0f;
			mods->has_flags &= ~MOD_SPEED;
			break;

		case MOD_NONE:
		default:
			break;
	}
}