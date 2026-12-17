#include "tilemap.h"

#include <SDL3_image/SDL_image.h>
#include <math.h>
#include <stddef.h>
#include <stdlib.h>

#include "./util/ansi_colors.h"
#include "game_settings.h"

TileMap* tilemap_create(int rows, int cols, SDL_Renderer* renderer) {
	if (rows <= 0 || cols <= 0) {
		LOG_WARN("tilemap not created");
		return NULL;
	}

	size_t count = (size_t)rows * (size_t)cols;

	TileMap* map = calloc(1, sizeof *map);
	if (!map) {
		return NULL;
	}

	map->rows = rows;
	map->cols = cols;

	map->ground_layer	 = malloc(count * sizeof *map->ground_layer);
	map->collision_layer = calloc(count, sizeof *map->collision_layer);
	map->wall_layer		 = calloc(count, sizeof *map->wall_layer);

	if (!map->ground_layer || !map->collision_layer || !map->wall_layer) {
		tilemap_destroy(map);
		return NULL;
	}

	for (size_t i = 0; i < count; i++) {
		int row = (int)(i / (size_t)map->cols);
		int col = (int)(i % (size_t)map->cols);

		bool is_border = (row == 0 || row == map->rows - 1 || col == 0 || col == map->cols - 1);

		if (is_border) {
			map->wall_layer[i]		= TILE_WALL;
			map->collision_layer[i] = COL_SOLID;
		}

		map->ground_layer[i] = TILE_GROUND;
	}

	map->texture = IMG_LoadTexture(renderer, TILESET_TEXTURE_PATH);
	if (!map->texture) {
		LOG_ERR("Map texture is NULL");
	} else {
		SDL_SetTextureScaleMode(map->texture, SDL_SCALEMODE_NEAREST);
	}

	return map;
}

TileTypes tilemap_get_tile(const TileMap* map, const TileTypes* layer, int row, int col) {
	if (!map || !layer || row < 0 || col < 0 || row >= map->rows || col >= map->cols) {
		return TILE_EMPTY;
	}
	return layer[(size_t)row * (size_t)map->cols + (size_t)col];
}

void tilemap_set_tile(TileMap* map, TileTypes* layer, int row, int col, TileTypes tile) {
	if (!map || !layer || row < 0 || col < 0 || row >= map->rows || col >= map->cols) {
		return;
	}
	layer[(size_t)row * (size_t)map->cols + (size_t)col] = tile;
}

bool tilemap_is_solid(const TileMap* map, int row, int col) {
	// Treating out-of-bounds as solid
	if (!map || row < 0 || col < 0 || row >= map->rows || col >= map->cols) {
		return true;
	}
	return map->collision_layer[(size_t)row * (size_t)map->cols + (size_t)col] == COL_SOLID;
}

SDL_FRect tile_get_src_rect(TileTypes tile, int atlas_cols) {
	int index	= (int)tile - 1; // Offset by 1 since TILE_EMPTY is 0
	int src_col = index % atlas_cols;
	int src_row = index / atlas_cols;

	return (SDL_FRect){.x = (float)(src_col * TILE_WIDTH),
					   .y = (float)(src_row * TILE_HEIGHT),
					   .w = (float)TILE_WIDTH,
					   .h = (float)TILE_HEIGHT};
}

void tilemap_render_layer(SDL_Renderer* renderer, const TileMap* map, const TileTypes* layer) {
	if (!renderer || !map || !map->texture || !layer) {
		return;
	}

	float tex_w = 0.0f;
	SDL_GetTextureSize(map->texture, &tex_w, NULL);
	int atlas_cols = (int)tex_w / TILE_WIDTH;
	if (atlas_cols <= 0) {
		return;
	}

	for (int row = 0; row < map->rows; row++) {
		for (int col = 0; col < map->cols; col++) {
			TileTypes tile = tilemap_get_tile(map, layer, row, col);
			if (tile == TILE_EMPTY) {
				continue;
			}

			SDL_FRect srcrect = tile_get_src_rect(tile, atlas_cols);
			SDL_FRect dstrect = {.x = (float)(col * TILE_WIDTH),
								 .y = (float)(row * TILE_HEIGHT),
								 .w = (float)TILE_WIDTH,
								 .h = (float)TILE_HEIGHT};

			SDL_RenderTexture(renderer, map->texture, &srcrect, &dstrect);
		}
	}
}

int tilemap_world_to_col(float world_x) {
	return (int)floorf(world_x / (float)TILE_WIDTH);
}

int tilemap_world_to_row(float world_y) {
	return (int)floorf(world_y / (float)TILE_HEIGHT);
}

void tilemap_world_to_tile(float world_x, float world_y, int* out_row, int* out_col) {
	if (out_row) {
		*out_row = tilemap_world_to_row(world_y);
	}
	if (out_col) {
		*out_col = tilemap_world_to_col(world_x);
	}
}

void tilemap_vec2_to_tile(Vec2 world_pos, int* out_row, int* out_col) {
	tilemap_world_to_tile(world_pos.x, world_pos.y, out_row, out_col);
}

float tilemap_col_to_world_x(int col) {
	return (float)(col * TILE_WIDTH);
}

float tilemap_row_to_world_y(int row) {
	return (float)(row * TILE_HEIGHT);
}

Vec2 tilemap_tile_to_world_center(int row, int col) {
	return (Vec2){
		.x = (float)(col * TILE_WIDTH) + ((float)TILE_WIDTH * 0.5f),
		.y = (float)(row * TILE_HEIGHT) + ((float)TILE_HEIGHT * 0.5f),
	};
}

void tilemap_destroy(TileMap* map) {
	if (!map) {
		return;
	}

	if (map->texture) {
		SDL_DestroyTexture(map->texture);
	}

	free(map->ground_layer);
	free(map->wall_layer);
	free(map->collision_layer);
	free(map);
}
