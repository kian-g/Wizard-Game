#pragma once

#include <stdbool.h>

typedef struct {
	float move_x;
	float move_y;
} InputState;

void input_init(InputState *input);
void input_update(InputState *input);
