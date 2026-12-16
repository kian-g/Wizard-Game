#include "src/input.h"
#include "src/player.h"
#include "src/projectile.h"
#include "src/projectile_pool.h"
#include "src/render.h"
#include "src/tilemap.h"
#include "src/util/ansi_colors.h"
#include "src/util/vec2.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>

int main() {
	if (!SDL_Init(SDL_INIT_VIDEO)) {
		LOG_ERR("SDL_Init failed: %s", SDL_GetError());
		return -1;
	}

	SDL_Window	 *window   = NULL;
	SDL_Renderer *renderer = NULL;

	int windowWidth	 = 1280;
	int windowHeight = 720;

	SDL_CreateWindowAndRenderer("Game", windowWidth, windowHeight, SDL_WINDOW_RESIZABLE, &window,
								&renderer);

	SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_PIXELART);

	SDL_SetRenderLogicalPresentation(renderer, 320, 180, SDL_LOGICAL_PRESENTATION_LETTERBOX);

	if (!SDL_SetRenderVSync(renderer, 1)) {
		LOG_WARN("VSync not enabled: %s", SDL_GetError());
	}

	InputState input;
	input_init(&input);

	ProjectilePool projectile_pool;
	projectile_pool_initialize(&projectile_pool);

	Player player;
	player_init(&player, &projectile_pool, (Vec2){100.0f, 100.0f}, renderer, "./assets/player.png");

	int pixelWidth;
	int pixelHeight;
	if (!SDL_GetRenderLogicalPresentation(renderer, &pixelWidth, &pixelHeight, NULL)) {
		LOG_ERR("SDL_GetRenderLogicalPresentation failed: %s", SDL_GetError());
		return -1;
	}
	TileMap *backgroundTiles =
		tilemap_create(pixelHeight / 16, pixelWidth / 16, renderer, "./assets/floor_tile.png");

	bool   running	  = true;
	Uint64 last_ticks = SDL_GetTicksNS();

	while (running) {
		SDL_Event event;
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) {
				running = false;
			}
		}

		Uint64 now = SDL_GetTicksNS();
		float  dt  = (float)(now - last_ticks) / 1000000000.0f;
		last_ticks = now;

		input_update(&input);
		player_update(&player, &input, dt);
		projectile_pool_update(&projectile_pool, dt);

		// DRAW
		SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
		SDL_RenderClear(renderer);

		tilemap_render(renderer, backgroundTiles);
		player_render(renderer, &player);

		for (size_t i = 0; i < sizeof(projectile_pool.items) / sizeof(projectile_pool.items[0]);
			 i++) {

			Projectile *p = &projectile_pool.items[i];
			if (!p->is_active) {
				continue;
			}

			projectile_render(renderer, p);
		}

		SDL_RenderPresent(renderer);
	};

	// Game cleanup

	player_destroy(&player);

	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}
