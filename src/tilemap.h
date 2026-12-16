#pragma once

#import <SDL3/SDL_render.h>

typedef enum {
	EMPTY,
	GROUND,
} TileTypes;

typedef struct {
	int			 cols;
	int			 rows;
	SDL_Texture *texture;
	TileTypes	*tiles; // Index at y * width + x
} TileMap;

TileMap *tilemap_create(int rows, int cols, SDL_Renderer *renderer, char *texture_path);
int		 tilemap_get_tile(TileMap *map, int row, int col);
void	 tilemap_set_tile(TileMap *map, int row, int col, TileTypes tileType);
void	 tilemap_destroy(TileMap *tilemap);