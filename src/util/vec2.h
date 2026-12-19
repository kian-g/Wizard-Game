#pragma once

#include <math.h>

typedef struct {
	float x;
	float y;
} Vec2;

static inline Vec2 vec2_zero() {
	return (Vec2){0.0f, 0.0f};
}

static inline Vec2 vec2_add(Vec2 v1, Vec2 v2) {
	return (Vec2){v1.x + v2.x, v1.y + v2.y};
}

static inline Vec2 vec2_sub(Vec2 v1, Vec2 v2) {
	return (Vec2){v1.x - v2.x, v1.y - +v2.y};
}

static inline Vec2 vec2_scalar_mult(Vec2 v, float s) {
	return (Vec2){v.x * s, v.y * s};
}

static inline void vec2_normalize_inplace(Vec2* v) {
	float mag = sqrtf(v->x * v->x + v->y * v->y);

	if (mag == 0) {
		return;
	}

	float inverse_mag = 1.0f / mag;
	v->x *= inverse_mag;
	v->y *= inverse_mag;
}

static inline float vec2_distance_to(const Vec2* v1, const Vec2* v2) {
	float dx = v2->x - v1->x;
	float dy = v2->y - v1->y;
	return sqrtf(dx * dx + dy * dy);
}
