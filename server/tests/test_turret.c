#include "../modules/ai.h"
#include <assert.h>
#include <stdio.h>

int main() {
    printf("[Turret Test] Starting...\n");
    init_turrets();
    int found = 0;
    for (int i = 0; i < MAX_TURRETS; ++i) {
        if (turrets[i].alive) {
            found = 1;
            break;
        }
    }
    assert(found);
    // Simulate turret update
    update_turrets();
    printf("[Turret Test] Passed!\n");
    return 0;
} 