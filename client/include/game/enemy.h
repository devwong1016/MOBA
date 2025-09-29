#ifndef ENEMY_H
#define ENEMY_H

#include <stdbool.h>
#include "graphics/texture.h"
#include "game/hero.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENEMY_MAX 16
#define ENEMY_MAX_FRAMES 8

typedef struct {
    float x, y;
    float vx, vy;
    int tile_x, tile_y;
    void* frames[ENEMY_MAX_FRAMES];
    int num_frames;
    int current_frame;
    float frame_timer;
    float frame_duration;
    int animation_state;
    float health;
    int alive;
} Enemy;

void enemy_init(Enemy* enemy, float x, float y);
void enemy_update(Enemy* enemy, const Hero* heroes, int num_heroes, float dt);
void enemy_render(const Enemy* enemy);

#ifdef __cplusplus
}
#endif

#endif // ENEMY_H 