#include "ai.h"
#include "../include/player.h"
#include "../include/neutrals.h"
#include "../include/obstacle.h"
#include <string.h>
#include <math.h>
#include "g_protocol.h"

#define MINION_TYPE_MELEE 0
#define MINION_TYPE_RANGED 1
#define MINIONS_PER_WAVE_MELEE 3
#define MINIONS_PER_WAVE_RANGED 1

MinionState minions[MAX_MINIONS];
int minion_cooldowns[MAX_MINIONS];
int minion_spawn_timer[2] = {0, 0};
TurretState turrets[MAX_TURRETS];
int turret_cooldowns[MAX_TURRETS];

// Damage a minion, set last_attacker_id, return 1 if minion dies, 0 otherwise
int damage_minion(int minion_id, int amount, int attacker_id) {
    if (minion_id < 0 || minion_id >= MAX_MINIONS) return 0;
    if (!minions[minion_id].alive) return 0;
    minions[minion_id].hp -= amount;
    minions[minion_id].last_attacker_id = attacker_id;
    if (minions[minion_id].hp <= 0) {
        minions[minion_id].alive = 0;
        return 1;
    }
    return 0;
}

// Damage a player, return 1 if player dies, 0 otherwise
int damage_player(int player_id, int amount, int attacker_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return 0;
    if (!players[player_id].alive) return 0;
    players[player_id].hp -= amount;
    // Optionally: track last attacker, assists, etc. here
    if (players[player_id].hp <= 0) {
        players[player_id].alive = 0;
        return 1;
    }
    return 0;
}

void init_minions() {
    memset(minions, 0, sizeof(minions));
    memset(minion_cooldowns, 0, sizeof(minion_cooldowns));
    minion_spawn_timer[0] = minion_spawn_timer[1] = 0;
    for (int i = 0; i < MAX_MINIONS; ++i) {
        minions[i].last_attacker_id = -1;
    }
}

void spawn_minion(int team, int lane) {
    for (int i = 0; i < MAX_MINIONS; ++i) {
        if (!minions[i].alive) {
            minions[i].id = i;
            minions[i].x = (team == 0) ? 0.0f : 100.0f;
            float lane_y[3] = {20.0f, 50.0f, 80.0f};
            minions[i].y = lane_y[(lane >= 0 && lane < 3) ? lane : 1];
            minions[i].hp = MINION_HP;
            minions[i].team = team;
            minions[i].lane = lane;
            minions[i].alive = 1;
            minions[i].last_attacker_id = -1;
            minion_cooldowns[i] = 0;
            break;
        }
    }
}

void spawn_minion_with_type(int team, int lane, int type) {
    for (int i = 0; i < MAX_MINIONS; ++i) {
        if (!minions[i].alive) {
            minions[i].id = i;
            minions[i].x = (team == 0) ? 0.0f : 100.0f;
            float lane_y[3] = {20.0f, 50.0f, 80.0f};
            minions[i].y = lane_y[(lane >= 0 && lane < 3) ? lane : 1];
            minions[i].hp = (type == MINION_TYPE_MELEE) ? MINION_HP : (MINION_HP / 2);
            minions[i].team = team;
            minions[i].lane = lane;
            minions[i].alive = 1;
            minions[i].last_attacker_id = -1;
            minion_cooldowns[i] = 0;
            // Optionally: set minion type, range, etc.
            break;
        }
    }
}

void spawn_minions_for_all_lanes() {
    for (int team = 0; team < 2; ++team) {
        for (int lane = 0; lane < 3; ++lane) {
            for (int m = 0; m < MINIONS_PER_WAVE_MELEE; ++m) {
                spawn_minion_with_type(team, lane, MINION_TYPE_MELEE);
            }
            for (int r = 0; r < MINIONS_PER_WAVE_RANGED; ++r) {
                spawn_minion_with_type(team, lane, MINION_TYPE_RANGED);
            }
        }
    }
}

void update_minions() {
    for (int m = 0; m < MAX_MINIONS; ++m) {
        if (!minions[m].alive) continue;
        if (minion_cooldowns[m] > 0) {
            minion_cooldowns[m]--;
            continue;
        }
        int target_type = 0, target_id = -1;
        float best_dist2 = MINION_ATTACK_RANGE * MINION_ATTACK_RANGE;
        // 1. Find closest enemy minion in lane and range
        for (int n = 0; n < MAX_MINIONS; ++n) {
            if (!minions[n].alive || minions[n].team == minions[m].team || minions[n].lane != minions[m].lane) continue;
            float dx = minions[n].x - minions[m].x;
            float dy = minions[n].y - minions[m].y;
            float dist2 = dx*dx + dy*dy;
            if (dist2 <= best_dist2) {
                target_type = 1; target_id = n; best_dist2 = dist2;
            }
        }
        // 2. If no enemy minion, find closest enemy hero in lane and range
        if (target_type == 0) {
            for (int p = 0; p < MAX_PLAYERS; ++p) {
                if (!players[p].alive || players[p].team == minions[m].team || players[p].lane != minions[m].lane) continue;
                float dx = players[p].x - minions[m].x;
                float dy = players[p].y - minions[m].y;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= best_dist2) {
                    target_type = 2; target_id = p; best_dist2 = dist2;
                }
            }
        }
        // 3. If no enemy minion or hero, find closest enemy turret in lane and range
        if (target_type == 0) {
            for (int t = 0; t < MAX_TURRETS; ++t) {
                if (!turrets[t].alive || turrets[t].team == minions[m].team || turrets[t].lane != minions[m].lane) continue;
                float dx = turrets[t].x - minions[m].x;
                float dy = turrets[t].y - minions[m].y;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= best_dist2) {
                    target_type = 3; target_id = t; best_dist2 = dist2;
                }
            }
        }
        // 4. Attack if target found, else advance
        if (target_id != -1) {
            if (target_type == 1) {
                int died = damage_minion(target_id, MINION_ATTACK_DAMAGE, minions[m].team);
                if (died) {
                    int last_attacker = minions[target_id].last_attacker_id;
                    if (last_attacker >= 0 && last_attacker < MAX_PLAYERS) {
                        award_gold(last_attacker, 20);
                        gain_experience(last_attacker, 10);
                    }
                }
            } else if (target_type == 2) {
                damage_player(target_id, MINION_ATTACK_DAMAGE, minions[m].team);
            } else if (target_type == 3) {
                // damage_turret(target_id, MINION_ATTACK_DAMAGE, minions[m].team);
            }
            minion_cooldowns[m] = MINION_ATTACK_COOLDOWN;
        } else {
            float target_x = (minions[m].team == 0) ? 100.0f : 0.0f;
            float dx = target_x - minions[m].x;
            float dy = 0.0f;
            float dist = sqrtf(dx*dx + dy*dy);
            if (dist > 0.1f) {
                float new_x = minions[m].x + MINION_MOVE_SPEED * (dx / dist);
                float new_y = minions[m].y;
                if (!collides_with_obstacle(new_x, new_y)) {
                    minions[m].x = new_x;
                    minions[m].y = new_y;
                }
            }
        }
    }
}

void init_turrets() {
    for (int i = 0; i < MAX_TURRETS; ++i) {
        turrets[i].id = i;
        turrets[i].x = (i < MAX_TURRETS/2) ? 10.0f : 90.0f;
        float lane_y[3] = {20.0f, 50.0f, 80.0f};
        int lane = i % 3;
        turrets[i].y = lane_y[lane];
        turrets[i].hp = 200;
        turrets[i].team = (i < MAX_TURRETS/2) ? 0 : 1;
        turrets[i].lane = lane;
        turrets[i].alive = 1;
        turret_cooldowns[i] = 0;
    }
}

void update_turrets() {
    for (int t = 0; t < MAX_TURRETS; ++t) {
        if (!turrets[t].alive) continue;
        if (turret_cooldowns[t] > 0) {
            turret_cooldowns[t]--;
            continue;
        }
        int aggro_pid = -1;
        float aggro_dist2 = TURRET_ATTACK_RANGE * TURRET_ATTACK_RANGE;
        // 1. Find enemy hero who most recently attacked an allied hero within range
        // (For demo, just pick the closest enemy hero in range. For real aggro, track attackers in PlayerState.)
        for (int p = 0; p < MAX_PLAYERS; ++p) {
            if (!players[p].alive) continue;
            if (players[p].team == turrets[t].team || players[p].lane != turrets[t].lane) continue;
            float dx = players[p].x - turrets[t].x;
            float dy = players[p].y - turrets[t].y;
            float dist2 = dx*dx + dy*dy;
            if (dist2 <= aggro_dist2) {
                aggro_pid = p;
                aggro_dist2 = dist2;
                break; // For now, just pick the first in range
            }
        }
        // 2. If no aggro hero, attack closest enemy minion in range
        int minion_id = -1;
        float minion_dist2 = TURRET_ATTACK_RANGE * TURRET_ATTACK_RANGE;
        if (aggro_pid == -1) {
            for (int m = 0; m < MAX_MINIONS; ++m) {
                if (!minions[m].alive) continue;
                if (minions[m].team == turrets[t].team || minions[m].lane != turrets[t].lane) continue;
                float dx = minions[m].x - turrets[t].x;
                float dy = minions[m].y - turrets[t].y;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= minion_dist2) {
                    minion_id = m;
                    minion_dist2 = dist2;
                }
            }
        }
        // 3. Attack
        if (aggro_pid != -1) {
            players[aggro_pid].hp -= TURRET_ATTACK_DAMAGE;
            if (players[aggro_pid].hp <= 0) {
                players[aggro_pid].alive = 0;
            }
            turret_cooldowns[t] = TURRET_ATTACK_COOLDOWN;
        } else if (minion_id != -1) {
            damage_minion(minion_id, TURRET_ATTACK_DAMAGE, -1); // -1: turret, not a player
            turret_cooldowns[t] = TURRET_ATTACK_COOLDOWN;
        }
        // (Optional: else, could attack closest enemy hero if no minions)
    }
} 