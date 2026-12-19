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
static const float PLAYER_SPEED		   = 65.0f;
static const int   PLAYER_WIDTH		   = 16;
static const int   PLAYER_HEIGHT	   = 16;
static const char* PLAYER_TEXTURE_PATH = "./assets/player.png";

// Projectile/Pool
#define PROJECTILE_POOL_MAX_PROJECTILES 100
static const char* PROJECTILE_TEXTURE_PATH		  = "./assets/projectile.png";
static const float PROJECTILE_POOL_SHOOT_COOLDOWN = 0.32f;
static const float PROJECTILE_SPEED				  = 95.0f;
static const float PROJECTILE_LIFESPAN			  = 5.0f;

// Projectile Modifiers
static const float MOD_HOMING_STRENGTH = 1.0f;

// Tilemap
static const char* TILESET_TEXTURE_PATH = "./assets/tileset.png";
static const int   TILE_WIDTH			= 16;
static const int   TILE_HEIGHT			= 16;