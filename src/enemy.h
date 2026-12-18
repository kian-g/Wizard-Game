#pragma once

#include <SDL3_image/SDL_image.h>

#include "collision.h"
#include "util/vec2.h"

typedef struct {
	Vec2		 position;
	Collider	 collider; // Local to position.
	float		 speed;
	SDL_Texture* texture;
	float		 max_health;
	float		 current_health;
	bool		 is_active;
} Enemy;

void	 enemy_init(Enemy* enemy, Vec2 position, SDL_Renderer* renderer);
void	 enemy_render(Enemy* enemy, SDL_Renderer* renderer);
void	 enemy_update(Enemy* enemy);
void	 destroy_enemy(Enemy* enemy);
Collider enemy_collider_at(const Enemy* enemy, Vec2 position);