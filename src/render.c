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

	if (!projectile || !projectile->texture) {
		return;
	}

	SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

	SDL_FRect rect = {projectile->position.x,
					  projectile->position.y,
					  projectile->texture->w,
					  projectile->texture->h};

	SDL_RenderTexture(renderer, projectile->texture, NULL, &rect);
}