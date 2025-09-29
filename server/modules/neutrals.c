#include "neutrals.h"
#include "g_protocol.h"
#include <string.h>
#include "logging.h"

NeutralCreep neutrals[MAX_NEUTRALS];

void init_neutrals() {
    memset(neutrals, 0, sizeof(neutrals));
    
    // Spawn initial neutral creeps at predefined locations
    spawn_neutral(0, 8.0f, 8.0f);   // Top-left jungle
    spawn_neutral(1, 24.0f, 8.0f);  // Top-right jungle
    spawn_neutral(2, 8.0f, 24.0f);  // Bottom-left jungle
    spawn_neutral(3, 24.0f, 24.0f); // Bottom-right jungle
}

void update_neutrals() {
    // Update neutral creep behavior (respawn, AI, etc.)
    for (int i = 0; i < MAX_NEUTRALS; ++i) {
        if (!neutrals[i].alive) {
            // Respawn logic could be added here
        }
    }
}

void spawn_neutral(int id, float x, float y) {
    if (id >= 0 && id < MAX_NEUTRALS) {
        neutrals[id].id = id;
        neutrals[id].x = x;
        neutrals[id].y = y;
        neutrals[id].hp = 100; // Default neutral creep HP
        neutrals[id].alive = 1;
    }
}

void damage_neutral(int id, int damage, int attacker_id) {
    if (id >= 0 && id < MAX_NEUTRALS && neutrals[id].alive) {
        neutrals[id].hp -= damage;
        if (neutrals[id].hp <= 0) {
            neutrals[id].alive = 0;
            neutrals[id].hp = 0;
            log_event("Objective taken: player_id=%d neutral_id=%d", attacker_id, id);
        }
    }
}