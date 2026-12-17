#pragma once

#include <SDL3/SDL_render.h>

#include "util/vec2.h"

typedef enum { TILE_EMPTY = 0, TILE_GROUND, TILE_WALL } TileTypes;
typedef enum { COL_NONE = 0, COL_SOLID } CollisionType;

typedef struct {
	int			 cols;
	int			 rows;
	SDL_Texture* texture;

	TileTypes* ground_layer;
	TileTypes* wall_layer;
	uint8_t*   collision_layer;
} TileMap;

TileMap*  tilemap_create(int rows, int cols, SDL_Renderer* renderer);
TileTypes tilemap_get_tile(const TileMap* map, const TileTypes* layer, int row, int col);
void	  tilemap_set_tile(TileMap* map, TileTypes* layer, int row, int col, TileTypes tile);
void	  tilemap_set_collision(TileMap* map, int row, int col, CollisionType type);
bool	  tilemap_is_solid(const TileMap* map, int row, int col);
int		  tilemap_world_to_col(float world_x);
int		  tilemap_world_to_row(float world_y);
void	  tilemap_world_to_tile(float world_x, float world_y, int* out_row, int* out_col);
void	  tilemap_vec2_to_tile(Vec2 world_pos, int* out_row, int* out_col);
float	  tilemap_col_to_world_x(int col);
float	  tilemap_row_to_world_y(int row);
Vec2	  tilemap_tile_to_world_center(int row, int col);
SDL_FRect tile_get_src_rect(TileTypes tile, int atlas_cols);
void	  tilemap_render_layer(SDL_Renderer* renderer, const TileMap* map, const TileTypes* layer);
void	  tilemap_destroy(TileMap* map);