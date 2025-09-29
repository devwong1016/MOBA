#include "../modules/ai.h"
#include <assert.h>
#include <stdio.h>

int main() {
    printf("[Minion Test] Starting...\n");
    init_minions();
    spawn_minion(0, 0);
    int found = 0;
    for (int i = 0; i < MAX_MINIONS; ++i) {
        if (minions[i].alive) {
            found = 1;
            break;
        }
    }
    assert(found);
    // Simulate minion update
    update_minions();
    printf("[Minion Test] Passed!\n");
    return 0;
} 