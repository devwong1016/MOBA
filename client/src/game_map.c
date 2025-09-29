#include "game_map.h"
#include <math.h>
#include <string.h>
#include <float.h>
#include "graphics/renderer_2d.h"
#include "graphics/texture.h"

// --- Internal/static variables (camera, lighting, etc.) ---
static float cam_x = 0, cam_y = 0;
static float cam_target_x = 0, cam_target_y = 0;
static float cam_lerp_speed = 6.0f;
static int use_isometric = 1;
static int show_iso_grid = 1;
static Texture* iso_tile_texture = NULL;
static Texture* map_bg = NULL;

void game_map_set_bg_texture(Texture* tex) {
    map_bg = tex;
}

// --- API Implementations ---

void game_map_init(GameMap* map) {
    memset(map->tiles, 0, sizeof(map->tiles));
    // Example: add a solid block area
    for (int y = 10; y < 15; ++y)
        for (int x = 10; x < 15; ++x)
            map->tiles[y][x] = 1;
}

void game_map_update(GameMap* map, Hero* heroes, int num_heroes, Enemy* enemies, int num_enemies, float dt) {
    // Update all heroes
    for (int i = 0; i < num_heroes; ++i) {
        hero_update(&heroes[i], map, dt);
    }
    // Update all enemies
    for (int i = 0; i < num_enemies; ++i) {
        enemy_update(&enemies[i], heroes, num_heroes, dt);
    }
    // Camera follow first hero (example)
    cam_target_x = heroes[0].x - 640;
    cam_target_y = heroes[0].y - 360;
    cam_x += (cam_target_x - cam_x) * fminf(cam_lerp_speed * dt, 1.0f);
    cam_y += (cam_target_y - cam_y) * fminf(cam_lerp_speed * dt, 1.0f);
}

void game_map_render(const GameMap* map, const Hero* heroes, int num_heroes, const Enemy* enemies, int num_enemies, bool show_grid) {

    // Draw map background texture if set
    if (map_bg) {
        
        renderer2d_draw_texture(-cam_x, -cam_y, MAP_WIDTH * TILE_SIZE, MAP_HEIGHT * TILE_SIZE, map_bg, 1.0f);
    }

    // Draw map tiles
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            float wx = x * TILE_SIZE + TILE_SIZE / 2.0f;
            float wy = y * TILE_SIZE + TILE_SIZE / 2.0f;
            if (map->tiles[y][x]) {
                renderer2d_draw_quad(wx - cam_x - TILE_SIZE/2, wy - cam_y - TILE_SIZE/2, TILE_SIZE, TILE_SIZE, 0.3f, 0.3f, 0.3f, 0.1f);
            } else {
                renderer2d_draw_quad(wx - cam_x - TILE_SIZE/2, wy - cam_y - TILE_SIZE/2, TILE_SIZE, TILE_SIZE, 0.6f, 0.6f, 0.6f, 0.3f);
            }
        }
    }
    
    // Draw heroes
    for (int i = 0; i < num_heroes; ++i) {
        int state = heroes[i].animation_state;
        int frame = heroes[i].current_frame;
        void* tex = heroes[i].frames[state][frame];
        float wx = heroes[i].x - cam_x;
        float wy = heroes[i].y - cam_y;
        if (tex) {
            renderer2d_draw_texture(wx - TILE_SIZE/2, wy - TILE_SIZE/2, TILE_SIZE, TILE_SIZE, (Texture*)tex, 1.0f);
        } else {
            renderer2d_draw_quad(wx - TILE_SIZE/2, wy - TILE_SIZE/2, TILE_SIZE, TILE_SIZE, 0.2f, 0.7f, 0.2f, 1.0f);
        }
        // Health bar
        float bar_w = TILE_SIZE * 0.8f;
        float bar_h = 8;
        float health_w = bar_w * heroes[i].health;
        renderer2d_draw_quad(wx - bar_w/2, wy - TILE_SIZE/2 - 14, bar_w, bar_h, 0.2f, 0.2f, 0.2f, 0.7f);
        renderer2d_draw_quad(wx - bar_w/2, wy - TILE_SIZE/2 - 14, health_w, bar_h, 0.2f, 0.8f, 0.2f, 0.9f);
    }
    // Draw enemies
    for (int i = 0; i < num_enemies; ++i) {
        enemy_render(&enemies[i]);
    }
    // Optionally draw grid
    if (show_grid) {
        for (int y = 0; y <= MAP_HEIGHT; ++y) {
            renderer2d_draw_quad(0, y * TILE_SIZE - cam_y, MAP_WIDTH * TILE_SIZE, 1, 1, 1, 1, 0.1f);
        }
        for (int x = 0; x <= MAP_WIDTH; ++x) {
            renderer2d_draw_quad(x * TILE_SIZE - cam_x, 0, 1, MAP_HEIGHT * TILE_SIZE, 1, 1, 1, 0.1f);
        }
    }
}

// --- Utility Functions ---
bool map_is_solid(const GameMap* map, int tx, int ty) {
    if (tx < 0 || ty < 0 || tx >= MAP_WIDTH || ty >= MAP_HEIGHT) return true;
    return map->tiles[ty][tx] != 0;
}

void world_to_tile(float wx, float wy, int* tx, int* ty) {
    *tx = (int)(wx / TILE_SIZE);
    *ty = (int)(wy / TILE_SIZE);
}

void tile_to_world(int tx, int ty, float* wx, float* wy) {
    *wx = tx * TILE_SIZE + TILE_SIZE / 2.0f;
    *wy = ty * TILE_SIZE + TILE_SIZE / 2.0f;
}

bool hero_move_to_tile(Hero* hero, const GameMap* map, int tile_x, int tile_y) {
    if (!map_is_solid(map, tile_x, tile_y)) {
        tile_to_world(tile_x, tile_y, &hero->x, &hero->y);
        hero->tile_x = tile_x;
        hero->tile_y = tile_y;
        return true;
    }
    return false;
} 