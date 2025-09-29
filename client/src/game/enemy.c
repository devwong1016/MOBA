#include "game/enemy.h"
#include <string.h>
#include <math.h>

void enemy_init(Enemy* enemy, float x, float y) {
    memset(enemy, 0, sizeof(Enemy));
    enemy->x = x;
    enemy->y = y;
    enemy->health = 1.0f;
    enemy->alive = 1;
    enemy->frame_duration = 0.15f;
}

void enemy_update(Enemy* enemy, const Hero* heroes, int num_heroes, float dt) {
    if (!enemy->alive) return;
    // Simple AI: move toward nearest hero
    float min_dist = 1e9f;
    int target = -1;
    for (int i = 0; i < num_heroes; ++i) {
        float dx = heroes[i].x - enemy->x;
        float dy = heroes[i].y - enemy->y;
        float dist = sqrtf(dx*dx + dy*dy);
        if (dist < min_dist) { min_dist = dist; target = i; }
    }
    if (target >= 0) {
        float dx = heroes[target].x - enemy->x;
        float dy = heroes[target].y - enemy->y;
        float len = sqrtf(dx*dx + dy*dy);
        if (len > 1e-3f) {
            float speed = 60.0f;
            enemy->vx = (dx / len) * speed;
            enemy->vy = (dy / len) * speed;
        }
        // Attack if close
        if (min_dist < 32.0f) {
            // TODO: Implement attack logic
        }
    }
    enemy->x += enemy->vx * dt;
    enemy->y += enemy->vy * dt;
    // Animation
    int frames = enemy->num_frames;
    if (frames > 0) {
        enemy->frame_timer += dt;
        if (enemy->frame_timer >= enemy->frame_duration) {
            enemy->frame_timer = 0;
            enemy->current_frame = (enemy->current_frame + 1) % frames;
        }
    }
}

void enemy_render(const Enemy* enemy) {
    // TODO: Implement rendering using renderer2d and enemy->frames
} 