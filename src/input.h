#pragma once

#include <SDL3/SDL_render.h>
#include <stdbool.h>

typedef struct {
	bool  move_up;
	bool  move_down;
	bool  move_right;
	bool  move_left;
	bool  quit_requested;
	bool  left_mouse_button_down;
	bool  right_mouse_button_down;
	float mouse_window_x;
	float mouse_window_y;
	float virtual_mouse_x;
	float virtual_mouse_y;
} InputState;

void input_update(InputState* input, SDL_Renderer* renderer);
