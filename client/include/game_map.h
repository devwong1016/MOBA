#ifndef GAME_MAP_H
#define GAME_MAP_H

#include <stdbool.h>
#include "graphics/texture.h"
#include "game/hero.h"
#include "game/enemy.h"

#ifdef __cplusplus
extern "C" {
#endif

// --- Constants ---
#define MAP_WIDTH  64
#define MAP_HEIGHT 64
#define TILE_SIZE  64

// --- Map Struct ---
typedef struct {
    int tiles[MAP_HEIGHT][MAP_WIDTH];
} GameMap;

// --- API ---
void game_map_init(GameMap* map);
void game_map_update(GameMap* map, Hero* heroes, int num_heroes, Enemy* enemies, int num_enemies, float dt);
void game_map_render(const GameMap* map, const Hero* heroes, int num_heroes, const Enemy* enemies, int num_enemies, bool show_grid);
// Set the background texture for the main map rendering
void game_map_set_bg_texture(Texture* tex);

bool map_is_solid(const GameMap* map, int tx, int ty);
void world_to_tile(float wx, float wy, int* tx, int* ty);
void tile_to_world(int tx, int ty, float* wx, float* wy);
bool hero_move_to_tile(Hero* hero, const GameMap* map, int tile_x, int tile_y);

#ifdef __cplusplus
}
#endif

#endif // GAME_MAP_H 