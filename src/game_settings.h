#pragma once

// Game
static const int VIRTUAL_WIDTH	= 320;
static const int VIRTUAL_HEIGHT = 180;
typedef enum {
	EVENT_PLAYER_START_MOVEMENT,
	EVENT_PLAYER_END_MOVEMENT,
	EVENT_PLAYER_SHOOT,
	EVENT_PROJECTILE_SPAWN,
	EVENT_PROJECTILE_DESPAWN,
	EVENT_PROJECTILE_POOL_EMPTY,
	EVENT_PROJECTILE_POOL_FULL,
} EventType;

// Player
static const float PLAYER_SPEED		   = 75.0f;
static const int   PLAYER_WIDTH		   = 16;
static const int   PLAYER_HEIGHT	   = 16;
static const char* PLAYER_TEXTURE_PATH = "./assets/player.png";

// Projectile/Pool
#define PROJECTILE_POOL_MAX_PROJECTILES 100
static const int   PROJECTILE_BOUNDING_WIDTH	  = 5;
static const int   PROJECTILE_BOUNDING_HEIGHT	  = 5;
static const float PROJECTILE_POOL_SHOOT_COOLDOWN = 0.001f;
static const float PROJECTILE_SPEED				  = 80.0f;
static const float PROJECTILE_LIFESPAN			  = 2.0f;

// Tilemap
static const char* TILEMAP_TEXTURE_PATH = "./assets/floor_tile.png";
static const int   TILE_WIDTH			= 16;
static const int   TILE_HEIGHT			= 16;