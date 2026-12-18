#include "projectile.h"

#include <SDL3_image/SDL_image.h>

#include "collision.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

Collider projectile_collider_at(const Projectile* projectile, Vec2 position) {
	return collider_translated(projectile->collider, position);
}

void projectile_update(Projectile* projectile, TileMap* map, float dt) {
	if (!projectile) {
		LOG_ERR("projectile is NULL");
		return;
	}

	projectile->time_alive += dt;
	if (projectile->time_alive >= projectile->lifespan) {
		projectile->should_die = true;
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