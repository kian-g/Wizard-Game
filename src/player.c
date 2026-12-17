#include "player.h"

#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

#include "collision.h"
#include "game_settings.h"
#include "input.h"
#include "projectile.h"
#include "projectile_pool.h"
#include "tilemap.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

static SDL_Renderer* s_renderer;

void player_init(Player*		 player,
				 ProjectilePool* projectile_pool,
				 Vec2			 spawn_position,
				 SDL_Renderer*	 renderer,
				 TileMap*		 map) {
	if (!player || !projectile_pool) {
		LOG_ERR("Failed to initialize player");
		return;
	}

	s_renderer = renderer;

	player->velocity_vector		 = vec2_zero();
	player->position			 = spawn_position;
	player->speed				 = PLAYER_SPEED;
	player->projectile_pool		 = projectile_pool;
	player->tilemap				 = map;
	player->projectile_modifiers = (ProjectileModifiers){0};

	player->texture = IMG_LoadTexture(renderer, PLAYER_TEXTURE_PATH);

	if (!player->texture) {
		LOG_ERR("Player texture is NULL");
	}
}

void player_update(Player* player, const InputState* input, float dt) {
	if (!player) {
		return;
	}

	// Move
	Vec2 move_vec = vec2_zero();
	if (input->move_down) {
		move_vec.y += 1;
	}
	if (input->move_up) {
		move_vec.y -= 1;
	}
	if (input->move_left) {
		move_vec.x -= 1;
	}
	if (input->move_right) {
		move_vec.x += 1;
	}
	vec2_normalize_inplace(&move_vec);

	Vec2 desired_position =
		vec2_add(player->position, vec2_scalar_mult(move_vec, dt * player->speed));
	SDL_FRect hitbox = {
		.x = desired_position.x, .y = desired_position.y, .w = PLAYER_WIDTH, .h = PLAYER_HEIGHT};

	if (!collision_rect_hits_tilemap(player->tilemap, hitbox)) {
		player->position = desired_position;
	}

	// Shoot
	if (player->projectile_pool->can_shoot && input->left_mouse_button_down) {
		float half_w = player->projectile_pool->projectile_bounding_height / 2.0f;
		float half_h = player->projectile_pool->projectile_bounding_height / 2.0f;

		Vec2 spawn_pos = {player->position.x + (PLAYER_WIDTH / 2.0f) - half_w,
						  player->position.y + (PLAYER_HEIGHT / 2.0f) - half_h};

		Vec2 target_pos = {input->virtual_mouse_x - half_w, input->virtual_mouse_y - half_h};

		Vec2 direction_vector = {target_pos.x - spawn_pos.x, target_pos.y - spawn_pos.y};

		float len_sq =
			direction_vector.x * direction_vector.x + direction_vector.y * direction_vector.y;
		if (len_sq > 1e-6f) {
			vec2_normalize_inplace(&direction_vector);
			Projectile* spawned =
				projectile_pool_spawn(player->projectile_pool, spawn_pos, direction_vector);

			if (spawned) {
				projectile_init(player->projectile_pool, spawned);
				projectile_apply_modifiers(spawned, &player->projectile_modifiers);
			}
		}
	}
}

void player_destroy(Player* player) {
	if (!player) {
		return;
	}

	if (player->texture) {
		SDL_DestroyTexture(player->texture);
		player->texture = NULL;
	}
}
