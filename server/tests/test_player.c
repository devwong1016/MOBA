#include "../include/player.h"
#include <assert.h>
#include <stdio.h>

int main() {
    printf("[Player Test] Starting...\n");
    init_player_stats();
    int pid = add_player();
    assert(pid >= 0);
    players[pid].gold = 200;
    int ok = buy_item(pid, ITEM_TYPE_HP);
    assert(ok == 1);
    assert(players[pid].hp > 100);
    ok = sell_item(pid, 0);
    assert(ok == 1);
    assert(players[pid].items[0].type == 0);
    players[pid].hp = 0;
    respawn_player(pid);
    assert(players[pid].alive == 1);
    printf("[Player Test] Passed!\n");
    return 0;
} 