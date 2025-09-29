#include "../include/player.h"
#include "../modules/ai.h"
#include <assert.h>
#include <stdio.h>

int main() {
    printf("[AI Test] Starting...\n");
    init_player_stats();
    int pid = add_player();
    assert(pid >= 0);
    players[pid].is_bot = 1;
    players[pid].lane = 1;
    players[pid].alive = 1;
    // Simulate a bot update
    update_bots();
    printf("[AI Test] Passed!\n");
    return 0;
} 