#pragma once

#include <SDL3/SDL.h>

#include "player.h"
#include "projectile.h"
#include "tilemap.h"

typedef struct {
	SDL_Renderer* renderer;
	Player*		  player;
	TileMap*	  tileMap;
} RenderSetup;

void render_init(RenderSetup* renderSetup);
void player_render(SDL_Renderer* renderer, Player* player);
void tilemap_render(SDL_Renderer* renderer, TileMap* map);
void projectile_render(SDL_Renderer* renderer, Projectile* projectile);