#include "input.h"

#include <SDL3/SDL.h>
#include <math.h>

void input_init(InputState* input) {
	if (!input) {
		return;
	}

	input->move_x = 0.0f;
	input->move_y = 0.0f;
}

void input_update(InputState* input) {
	// TODO: Make input more agnostic (#25)
	// TODO: Don't calculate player movement from keyboard (parent: #25) (#28)
	// TODO: Add mouse input here (parent: #25) (#29)

	if (!input) {
		return;
	}

	const bool* keys = SDL_GetKeyboardState(NULL);

	float x = 0.0f;
	float y = 0.0f;

	if (keys[SDL_SCANCODE_W]) {
		y -= 1.0f;
	}

	if (keys[SDL_SCANCODE_S]) {
		y += 1.0f;
	}

	if (keys[SDL_SCANCODE_A]) {
		x -= 1.0f;
	}

	if (keys[SDL_SCANCODE_D]) {
		x += 1.0f;
	}

	float mag = (x != 0 || y != 0) ? sqrtf(x * x + y * y) : 1;

	input->move_x = x / mag;
	input->move_y = y / mag;
}
