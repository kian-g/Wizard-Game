#include "tilemap.h"
#include "./util/ansi_colors.h"
#include <SDL3_image/SDL_image.h>
#include <stddef.h>
#include <stdlib.h>

TileMap *tilemap_create(int rows, int cols, SDL_Renderer *renderer, char *texture_path) {
	if (rows <= 0 || cols <= 0 || !renderer || !texture_path) {
		LOG_WARN("tilemap not created");
		return NULL;
	}

	size_t count = (size_t)rows * (size_t)cols;

	TileMap *map = malloc(sizeof *map);
	if (!map) {
		return NULL;
	}

	map->tiles = malloc(count * sizeof *map->tiles);
	if (!map->tiles) {
		free(map);
		return NULL;
	}

	map->rows = rows;
	map->cols = cols;

	for (int row = 0; row < map->rows; row++) {
		for (int col = 0; col < map->cols; col++) {
			tilemap_set_tile(map, row, col, GROUND);
		}
	}

	map->texture = IMG_LoadTexture(renderer, texture_path);

	if (!map->texture) {
		LOG_ERR("Map texture is NULL");
	}

	return map;
}

int tilemap_get_tile(TileMap *map, int row, int col) {
	// Index at y * width + x
	return map->tiles[(size_t)row * (size_t)map->cols + (size_t)col];
}

void tilemap_set_tile(TileMap *map, int row, int col, TileTypes tileType) {
	if (!map || row < 0 || col < 0 || row >= map->rows || col >= map->cols) {
		return;
	}

	map->tiles[(size_t)row * (size_t)map->cols + (size_t)col] = tileType;
}

void tilemap_destroy(TileMap *map) {
	if (!map) {
		return;
	}

	SDL_DestroyTexture(map->texture);
	free(map->tiles);
	free(map);
}