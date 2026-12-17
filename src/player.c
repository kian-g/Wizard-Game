#include "player.h"

#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

#include "game_settings.h"
#include "input.h"
#include "projectile_pool.h"
#include "util/ansi_colors.h"
#include "util/vec2.h"

static SDL_Renderer* s_renderer;

void player_init(Player*		 player,
				 ProjectilePool* projectile_pool,
				 Vec2			 spawn_position,
				 SDL_Renderer*	 renderer) {
	if (!player || !projectile_pool) {
		LOG_ERR("Failed to initialize player");
		return;
	}

	s_renderer = renderer;

	player->velocity_vector = vec2_zero();
	player->position		= spawn_position;
	player->speed			= PLAYER_SPEED;
	player->projectile_pool = projectile_pool;

	player->texture = IMG_LoadTexture(renderer, PLAYER_TEXTURE_PATH);

	if (!player->texture) {
		LOG_ERR("Player texture is NULL");
	}
}

void player_update(Player* player, InputState* input, float dt) {
	if (!player) {
		return;
	}

	player->velocity_vector.x = input->move_x;
	player->velocity_vector.y = input->move_y;

	// Move
	player->position =
		vec2_add(player->position, vec2_scalar_mult(player->velocity_vector, player->speed * dt));

	// Shoot
	float				 mouse_x;
	float				 mouse_y;
	SDL_MouseButtonFlags buttons = SDL_GetMouseState(&mouse_x, &mouse_y);
	SDL_RenderCoordinatesFromWindow(s_renderer, mouse_x, mouse_y, &mouse_x, &mouse_y);

	if (buttons & SDL_BUTTON_LMASK & player->projectile_pool->can_shoot) {
		Vec2 direction_vector = (Vec2){mouse_x - player->position.x, mouse_y - player->position.y};
		vec2_normalize_inplace(&direction_vector);

		float spawn_x = (PLAYER_WIDTH / 2.0f) - (PROJECTILE_BOUNDING_WIDTH / 2.0f);
		float spawn_y = (PLAYER_HEIGHT / 2.0f) + -(PROJECTILE_BOUNDING_HEIGHT / 2.0f);

		projectile_pool_spawn(player->projectile_pool,
							  (Vec2){player->position.x + spawn_x, player->position.y + spawn_y},
							  direction_vector);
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
