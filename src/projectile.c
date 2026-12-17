#include "projectile.h"

#include "collision.h"
#include "game_settings.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

void projectile_update(Projectile* projectile, TileMap* map, float dt) {
	if (!projectile) {
		LOG_ERR("projectile is NULL");
	}

	projectile->time_alive += dt;
	if (projectile->time_alive >= projectile->lifespan) {
		projectile->should_die = true;
	}

	Vec2 desired_position =
		vec2_add(projectile->position, vec2_scalar_mult(projectile->dir, projectile->speed * dt));

	SDL_FRect hitbox = {.x = desired_position.x,
						.y = desired_position.y,
						.w = PROJECTILE_BOUNDING_WIDTH,
						.h = PROJECTILE_BOUNDING_HEIGHT};
	if (collision_rect_hits_tilemap(map, hitbox)) {
		projectile->should_die = true;
	}

	projectile->position = desired_position;
}
