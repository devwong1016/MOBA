#include "obstacle.h"
#include "g_protocol.h"
#include <string.h>

static Obstacle obstacles[MAX_OBSTACLES];

void init_obstacles() {
    for (int i = 0; i < MAX_OBSTACLES; ++i) {
        obstacles[i].id = i;
        obstacles[i].x = 40.0f + (i % 4) * 10.0f;
        obstacles[i].y = 20.0f + (i / 4) * 20.0f;
        obstacles[i].w = 5.0f;
        obstacles[i].h = 5.0f;
    }
}

int collides_with_obstacle(float x, float y) {
    for (int i = 0; i < MAX_OBSTACLES; ++i) {
        if (x >= obstacles[i].x && x <= obstacles[i].x + obstacles[i].w &&
            y >= obstacles[i].y && y <= obstacles[i].y + obstacles[i].h) {
            return 1;
        }
    }
    return 0;
} 