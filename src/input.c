#include "input.h"

#include <SDL3/SDL.h>

void input_update(InputState* state, SDL_Renderer* renderer) {
	SDL_Event event;
	while (SDL_PollEvent(&event)) {
		switch (event.type) {
			case SDL_EVENT_QUIT:
				state->quit_requested = true;
				break;

			case SDL_EVENT_MOUSE_BUTTON_DOWN:
				if (event.button.button == SDL_BUTTON_LEFT) {
					state->left_mouse_button_down = true;
				}
				if (event.button.button == SDL_BUTTON_RIGHT) {
					state->right_mouse_button_down = true;
				}
				break;

			case SDL_EVENT_MOUSE_BUTTON_UP:
				if (event.button.button == SDL_BUTTON_LEFT) {
					state->left_mouse_button_down = false;
				}
				if (event.button.button == SDL_BUTTON_RIGHT) {
					state->right_mouse_button_down = false;
				}
				break;

			default:
				break;
		}
	}

	// Update mouse position
	SDL_GetMouseState(&state->mouse_window_x, &state->mouse_window_y);
	if (renderer != NULL) {
		SDL_RenderCoordinatesFromWindow(renderer,
										state->mouse_window_x,
										state->mouse_window_y,
										&state->virtual_mouse_x,
										&state->virtual_mouse_y);
	}

	// Auto updated by SDL_PollEvent
	const bool* keys  = SDL_GetKeyboardState(NULL);
	state->move_up	  = keys[SDL_SCANCODE_W];
	state->move_down  = keys[SDL_SCANCODE_S];
	state->move_left  = keys[SDL_SCANCODE_A];
	state->move_right = keys[SDL_SCANCODE_D];
}