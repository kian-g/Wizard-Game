#include "player.h"

#include <SDL3_image/SDL_image.h>
#include <_string.h>
#include <stdbool.h>
#include <stdlib.h>

#include "collision.h"
#include "game_settings.h"
#include "input.h"
#include "projectile.h"
#include "projectile_pool.h"
#include "tilemap.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

void player_init(Player*		 player,
				 ProjectilePool* projectile_pool,
				 Vec2			 spawn_position,
				 SDL_Renderer*	 renderer,
				 TileMap*		 map) {
	if (!player || !projectile_pool) {
		LOG_ERR("Failed to initialize player");
		return;
	}

	player->velocity_vector		 = vec2_zero();
	player->position			 = spawn_position;
	player->collider			 = collider_rect((SDL_FRect){0, 0, PLAYER_WIDTH, PLAYER_HEIGHT});
	player->speed				 = PLAYER_SPEED;
	player->projectile_pool		 = projectile_pool;
	player->tilemap				 = map;
	player->projectile_modifiers = (ProjectileModifiers){};

	projectile_add_modifier(
		&player->projectile_modifiers, MOD_HOMING, (ProjectileModifierValue){.b = true});

	player->texture = IMG_LoadTexture(renderer, PLAYER_TEXTURE_PATH);

	if (!player->texture) {
		LOG_ERR("Player texture is NULL");
	}
}

Collider player_collider_at(const Player* player, Vec2 position) {
	return collider_translated(player->collider, position);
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
	if (!collider_hits_tilemap(player_collider_at(player, desired_position), player->tilemap)) {
		player->position = desired_position;
	}

	// Shoot
	ProjectilePool* pool = player->projectile_pool;
	if (pool->can_shoot && input->left_mouse_button_down) {
		const SDL_Texture* texture	 = pool->shared_texture;
		Vec2			   center	 = {player->position.x + PLAYER_WIDTH / 2.0f,
										player->position.y + PLAYER_HEIGHT / 2.0f};
		Vec2			   spawn_pos = {center.x - texture->w / 2.0f, center.y - texture->h / 2.0f};
		Vec2			   direction_vector = {input->virtual_mouse_x - center.x,
											   input->virtual_mouse_y - center.y};

		float len_sq =
			direction_vector.x * direction_vector.x + direction_vector.y * direction_vector.y;
		if (len_sq > 1e-6f) {
			vec2_normalize_inplace(&direction_vector);
			Projectile* spawned = projectile_pool_spawn(pool, spawn_pos, direction_vector);

			if (spawned) {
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
