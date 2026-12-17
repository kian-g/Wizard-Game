#include "tilemap.h"

#include <SDL3_image/SDL_image.h>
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

	if (!map->ground_layer || !map->collision_layer) {
		tilemap_destroy(map);
		return NULL;
	}

	for (size_t i = 0; i < count; i++) {
		map->ground_layer[i] = TILE_GROUND;
	}

	map->texture = IMG_LoadTexture(renderer, TILEMAP_TEXTURE_PATH);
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

void tilemap_destroy(TileMap* map) {
	if (!map) {
		return;
	}

	if (map->texture) {
		SDL_DestroyTexture(map->texture);
	}

	free(map->ground_layer);
	free(map->collision_layer);
	free(map);
}
