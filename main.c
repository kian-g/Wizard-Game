#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>
#include <stdlib.h>

#include "src/collision.h"
#include "src/enemy.h"
#include "src/enemy_pool.h"
#include "src/game_settings.h"
#include "src/input.h"
#include "src/player.h"
#include "src/projectile.h"
#include "src/projectile_pool.h"
#include "src/render.h"
#include "src/tilemap.h"
#include "src/util/ansi_colors.h"
#include "src/util/vec2.h"

int main() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		LOG_ERR("SDL_Init failed: %s", SDL_GetError());
		return -1;
	}

	SDL_Window*	  window   = NULL;
	SDL_Renderer* renderer = NULL;

	int windowWidth	 = 1280;
	int windowHeight = 720;

	SDL_CreateWindowAndRenderer(
		"Game", windowWidth, windowHeight, SDL_WINDOW_RESIZABLE, &window, &renderer);

	SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_PIXELART);

	SDL_SetRenderLogicalPresentation(
		renderer, VIRTUAL_WIDTH, VIRTUAL_HEIGHT, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	if (!SDL_SetRenderVSync(renderer, 1)) {
		LOG_WARN("VSync not enabled: %s", SDL_GetError());
	}

	ProjectilePool projectile_pool;
	projectile_pool_initialize(renderer, &projectile_pool);

	int pixelWidth;
	int pixelHeight;
	if (!SDL_GetRenderLogicalPresentation(renderer, &pixelWidth, &pixelHeight, NULL)) {
		LOG_ERR("SDL_GetRenderLogicalPresentation failed: %s", SDL_GetError());
		return -1;
	}
	TileMap* tilemap = tilemap_create(pixelHeight / TILE_HEIGHT, pixelWidth / TILE_WIDTH, renderer);

	Player player;
	player_init(&player, &projectile_pool, (Vec2){100.0f, 100.0f}, renderer, tilemap);

	EnemyPool enemy_pool;
	if (!enemy_pool_initialize(renderer, &enemy_pool)) {
		return -1;
	}
	enemy_pool_spawn(&enemy_pool, (Vec2){40.0f, 40.0f});

	bool	   running	  = true;
	Uint64	   last_ticks = SDL_GetTicksNS();
	InputState input	  = {0};
	while (running) {
		input_update(&input, renderer);
		if (input.quit_requested) {
			running = false;
		}

		Uint64 now = SDL_GetTicksNS();
		float  dt  = (float)(now - last_ticks) / 1000000000.0f;
		last_ticks = now;

		player_update(&player, &input, dt);
		enemy_pool_update(&enemy_pool, dt);
		projectile_pool_update(&projectile_pool, tilemap, dt);

		for (size_t i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {
			Projectile* p = &projectile_pool.items[i];
			if (!p->is_active) {
				continue;
			}

			Collider bullet_box = projectile_collider_at(p, p->position);

			for (size_t j = 0; j < ENEMY_POOL_MAX_ENEMIES; j++) {
				Enemy* e = &enemy_pool.items[j];
				if (!e->is_active || e->current_health <= 0.0f) {
					continue;
				}

				Collider enemy_box = enemy_collider_at(e, e->position);
				if (collider_intersects(bullet_box, enemy_box)) {
					e->current_health -= 1.0f;
					projectile_pool_despawn(&projectile_pool, p);

					if (e->current_health <= 0.0f) {
						enemy_pool_despawn(&enemy_pool, e);
					}
					break;
				}
			}
		}

		// DRAW
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		tilemap_render_layer(renderer, tilemap, tilemap->ground_layer);
		enemy_pool_render(&enemy_pool, renderer);
		player_render(renderer, &player);
		tilemap_render_layer(renderer, tilemap, tilemap->wall_layer);

		for (size_t i = 0; i < PROJECTILE_POOL_MAX_PROJECTILES; i++) {

			Projectile* p = &projectile_pool.items[i];
			if (!p->is_active) {
				continue;
			}

			projectile_render(renderer, p);
		}

		SDL_RenderPresent(renderer);
	};

	// Game cleanup

	player_destroy(&player);
	enemy_pool_destroy(&enemy_pool);
	tilemap_destroy(tilemap);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
