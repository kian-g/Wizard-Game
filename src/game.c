#include "game.h"

#include "combat.h"
#include "game_settings.h"
#include "render.h"
#include "util/ansi_colors.h"

bool game_init(Game* game, SDL_Renderer* renderer) {
	SDL_zero(*game);
	projectile_pool_initialize(renderer, &game->projectile_pool);

	int pixel_width;
	int pixel_height;
	if (!SDL_GetRenderLogicalPresentation(renderer, &pixel_width, &pixel_height, NULL)) {
		LOG_ERR("SDL_GetRenderLogicalPresentation failed: %s", SDL_GetError());
		return false;
	}

	game->tilemap = tilemap_create(pixel_height / TILE_HEIGHT, pixel_width / TILE_WIDTH, renderer);
	if (!game->tilemap) {
		return false;
	}

	player_init(
		&game->player, &game->projectile_pool, (Vec2){100.0f, 100.0f}, renderer, game->tilemap);

	if (!enemy_pool_initialize(renderer, &game->enemy_pool)) {
		return false;
	}
	enemy_pool_spawn(&game->enemy_pool, (Vec2){40.0f, 40.0f});
	return true;
}

void game_update(Game* game, const InputState* input, float dt) {
	player_update(&game->player, input, dt);
	enemy_pool_update(&game->enemy_pool, dt);
	projectile_pool_update(&game->projectile_pool, &game->enemy_pool, game->tilemap, dt);
	combat_update(&game->projectile_pool, &game->enemy_pool);
}

void game_render(Game* game, SDL_Renderer* renderer) {
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
	SDL_RenderClear(renderer);

	TileMap* tilemap = game->tilemap;
	tilemap_render_layer(renderer, tilemap, tilemap->ground_layer);
	enemy_pool_render(&game->enemy_pool, renderer);
	player_render(renderer, &game->player);
	tilemap_render_layer(renderer, tilemap, tilemap->wall_layer);

	for (size_t i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {
		Projectile* p = &game->projectile_pool.items[i];
		if (!p->is_active) {
			continue;
		}

		projectile_render(renderer, p);
	}

	SDL_RenderPresent(renderer);
}

void game_destroy(Game* game) {
	player_destroy(&game->player);
	enemy_pool_destroy(&game->enemy_pool);
	tilemap_destroy(game->tilemap);
}
