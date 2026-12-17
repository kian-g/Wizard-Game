#include "render.h"

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

#include "player.h"
#include "util/ansi_colors.h"

void player_render(SDL_Renderer* renderer, Player* player) {
	if (!renderer) {
		LOG_ERR("*renderer is null");
		return;
	}

	if (!player) {
		LOG_ERR("*player is null");
		return;
	}

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

	SDL_FRect sizeRect = {
		player->position.x, player->position.y, player->texture->w, player->texture->h};
	SDL_RenderTexture(renderer, player->texture, NULL, &sizeRect);
}

void projectile_render(SDL_Renderer* renderer, Projectile* projectile) {
	if (!renderer) {
		LOG_ERR("*renderer is null");
		return;
	}

	if (!projectile) {
		LOG_ERR("*projectile is null");
	}

	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	SDL_FRect rect = {.x = projectile->position.x,
					  .y = projectile->position.y,
					  .w = projectile->bounding_width,
					  .h = projectile->bounding_height};

	SDL_RenderTexture(renderer, projectile->texture, NULL, &rect);
}