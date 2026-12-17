#pragma once

#include <SDL3/SDL_render.h>

typedef enum { TILE_EMPTY = 0, TILE_GROUND, TILE_WALL } TileTypes;
typedef enum { COL_NONE = 0, COL_SOLID } CollisionType;

typedef struct {
	int			 cols;
	int			 rows;
	SDL_Texture* texture;

	TileTypes* ground_layer;
	uint8_t*   collision_layer;
} TileMap;

TileMap*  tilemap_create(int rows, int cols, SDL_Renderer* renderer);
TileTypes tilemap_get_tile(const TileMap* map, const TileTypes* layer, int row, int col);
void	  tilemap_set_tile(TileMap* map, TileTypes* layer, int row, int col, TileTypes tile);
void	  tilemap_set_collision(TileMap* map, int row, int col, CollisionType type);
bool	  tilemap_is_solid(const TileMap* map, int row, int col);
SDL_FRect tile_get_src_rect(TileTypes tile, int atlas_cols);
void	  tilemap_render_layer(SDL_Renderer* renderer, const TileMap* map, const TileTypes* layer);
void	  tilemap_destroy(TileMap* map);