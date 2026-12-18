#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdbool.h>

#include "src/game.h"
#include "src/game_settings.h"
#include "src/input.h"
#include "src/util/ansi_colors.h"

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

	Game game;
	bool initialized = game_init(&game, renderer);
	if (initialized) {
		Uint64	   last_ticks = SDL_GetTicksNS();
		InputState input	  = {0};
		do {
			input_update(&input, renderer);

			Uint64 now = SDL_GetTicksNS();
			float  dt  = (float)(now - last_ticks) / 1000000000.0f;
			last_ticks = now;

			game_update(&game, &input, dt);
			game_render(&game, renderer);
		} while (!input.quit_requested);
	}

	game_destroy(&game);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();
	return initialized ? 0 : -1;
}
