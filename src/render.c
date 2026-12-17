#include "render.h"

#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

#include "game_settings.h"
#include "player.h"
#include "tilemap.h"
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

void tilemap_render(SDL_Renderer* renderer, TileMap* map) {
	if (!renderer) {
		LOG_ERR("*renderer is null");
		return;
	}

	if (!map) {
		LOG_ERR("*map is null");
		return;
	}

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

	for (int row = 0; row < map->rows; row++) {
		for (int col = 0; col < map->cols; col++) {
			SDL_FRect dstrect = {col * TILE_WIDTH, row * TILE_HEIGHT, TILE_WIDTH, TILE_HEIGHT};
			SDL_RenderTexture(renderer, map->texture, NULL, &dstrect);
		}
	}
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

	SDL_FRect rect = {
		.x = projectile->position.x,
		.y = projectile->position.y,
		.w = PROJECTILE_BOUNDING_WIDTH,
		.h = PROJECTILE_BOUNDING_HEIGHT,
	};

	SDL_RenderRect(renderer, &rect);
}