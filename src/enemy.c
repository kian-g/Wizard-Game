#include "enemy.h"

#include "util/ansi_colors.h"

void enemy_init(Enemy* enemy, Vec2 spawn_position, SDL_Renderer* renderer) {
	enemy->position		  = spawn_position;
	enemy->collider		  = collider_rect((SDL_FRect){0, 0, 16, 16});
	enemy->speed		  = 10;
	enemy->texture		  = IMG_LoadTexture(renderer, "./assets/enemy.png");
	enemy->max_health	  = 3.0f;
	enemy->current_health = enemy->max_health;
}

void enemy_render(Enemy* enemy, SDL_Renderer* renderer) {
	if (!renderer) {
		LOG_ERR("*renderer is null");
		return;
	}

	if (!enemy) {
		LOG_ERR("*enemy is null");
		return;
	}

	SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);

	SDL_FRect sizeRect = {
		enemy->position.x, enemy->position.y, enemy->texture->w, enemy->texture->h};
	SDL_RenderTexture(renderer, enemy->texture, NULL, &sizeRect);
}

Collider enemy_collider_at(const Enemy* enemy, Vec2 position) {
	return collider_translated(enemy->collider, position);
}

void enemy_update(Enemy* enemy) {
	if (enemy->current_health <= 0.0f) {
		destroy_enemy(enemy);
	}
}

void destroy_enemy(Enemy* enemy) {
	SDL_zero(*enemy);
}