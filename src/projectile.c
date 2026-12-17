#include "projectile.h"

#include "util/ansi_colors.h"

void projectile_update(Projectile* projectile, float dt) {
	if (!projectile) {
		LOG_ERR("projectile is NULL");
	}

	projectile->time_alive += dt;
	if (projectile->time_alive >= projectile->lifespan) {
		projectile->should_die = true;
	}

	projectile->position =
		vec2_add(projectile->position, vec2_scalar_mult(projectile->dir, projectile->speed * dt));
}
