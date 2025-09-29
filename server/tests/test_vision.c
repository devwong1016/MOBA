#include "../include/player.h"
#include "../modules/game.h"
#include <assert.h>
#include <stdio.h>

int main() {
    printf("[Vision Test] Starting...\n");
    init_game_state();
    players[0].alive = 1;
    players[0].team = 0;
    players[0].x = 5.0f;
    players[0].y = 5.0f;
    g_minions[0].alive = 1;
    g_minions[0].team = 0;
    g_minions[0].x = 6.0f;
    g_minions[0].y = 5.0f;
    update_vision();
    int visible = 0;
    for (int y = 0; y < MAP_HEIGHT; ++y) {
        for (int x = 0; x < MAP_WIDTH; ++x) {
            if (gs.vision[0][y][x]) visible = 1;
        }
    }
    assert(visible);
    printf("[Vision Test] Passed!\n");
    return 0;
} 