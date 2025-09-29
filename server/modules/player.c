#include "player.h"
#include <windows.h>
#include <string.h>
#include "g_protocol.h"
#include <math.h>
#include <stdio.h>
#include "game.h"
#include "logging.h"

#define MAX_MOVE_PER_TICK 1.5f // Example: max distance a player can move per tick

#define PLAYER_STATS_FILE "player_stats.txt"
#define LEADERBOARD_FILE "leaderboard.txt"
#define MATCH_RESULTS_FILE "match_results.txt"

#define ASSIST_WINDOW_TICKS 200 // 10 seconds at 20 ticks/sec

#define STEALTH_DURATION 200 // 10 seconds at 20 ticks/sec
#define STEALTH_BREAK_ON_ATTACK 1
#define STEALTH_BREAK_ON_DAMAGE 1

#define SHOP_ZONE_RADIUS 5.0f
#define BASE_X0 0.0f
#define BASE_X1 100.0f
#define BASE_Y0 50.0f
#define BASE_Y1 50.0f

#define ITEM_TYPE_HP 1
#define ITEM_TYPE_DMG 2
#define ITEM_TYPE_SPEED 3
#define MAX_ITEMS 10

#define ITEM_COST_HP 100
#define ITEM_COST_DMG 100
#define ITEM_COST_SPEED 100

static int last_seq[MAX_PLAYERS] = {0};
static int last_timestamp[MAX_PLAYERS] = {0};

PlayerState players[MAX_PLAYERS];
int player_count = 0;
int player_ready[MAX_PLAYERS] = {0};
int team_selection[MAX_PLAYERS] = {0};
int player_lobby_state = 0;
PlayerStats player_stats[MAX_PLAYERS] = {0};


void set_player_mutex(CRITICAL_SECTION* mutex) {
    state_mutex_ptr = mutex;
}

int add_player() {
    EnterCriticalSection(state_mutex_ptr);
    int team0_count = 0, team1_count = 0;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive && players[i].team == 0) team0_count++;
        if (players[i].alive && players[i].team == 1) team1_count++;
    }
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (!players[i].alive) {
            players[i].id = i;
            players[i].x = 0;
            players[i].y = 0;
            players[i].hp = 100;
            // Assign to team with fewer than 5 players
            if (team0_count < 5) {
                players[i].team = 0;
                team0_count++;
            } else {
                players[i].team = 1;
                team1_count++;
            }
            players[i].alive = 1;
            // Assign lane: distribute 0,1,2 (3 lanes) as evenly as possible
            int lane_counts[3] = {0, 0, 0};
            for (int j = 0; j < MAX_PLAYERS; ++j) {
                if (players[j].alive && players[j].team == players[i].team) {
                    int lane = players[j].lane;
                    if (lane >= 0 && lane < 3) lane_counts[lane]++;
                }
            }
            // Find all lanes with the minimum count
            int min_lane = 0;
            int min_count = lane_counts[0];
            for (int l = 1; l < 3; ++l) {
                if (lane_counts[l] < min_count) {
                    min_count = lane_counts[l];
                    min_lane = l;
                }
            }
            // If multiple lanes have the same min count, pick the lowest-numbered
            players[i].lane = min_lane;
            player_count++;
            log_event("Player joined: id=%d team=%d", players[i].id, players[i].team);
            LeaveCriticalSection(state_mutex_ptr);
            return i;
        }
    }
    LeaveCriticalSection(state_mutex_ptr);
    return -1;
}

void remove_player(int id) {
    EnterCriticalSection(state_mutex_ptr);
    if (id >= 0 && id < MAX_PLAYERS) {
        players[id].alive = 0;
        player_count--;
        log_event("Player left: id=%d team=%d", id, players[id].team);
    }
    LeaveCriticalSection(state_mutex_ptr);
}

void respawn_player(int pid) {
    if (pid < 0 || pid >= MAX_PLAYERS) return;
    // Assign spawn positions based on team and lane
    float lane_y[3] = {20.0f, 50.0f, 80.0f};
    players[pid].x = (players[pid].team == 0) ? 0.0f : 100.0f;
    players[pid].y = lane_y[(players[pid].lane >= 0 && players[pid].lane < 3) ? players[pid].lane : 1];
    players[pid].hp = 100;
    players[pid].alive = 1;
}

void award_gold(int player_id, int amount) {
    if (player_id >= 0 && player_id < MAX_PLAYERS) players[player_id].gold += amount;
}

void add_kill(int killer, int victim) {
    log_event("Player kill: killer_id=%d victim_id=%d", killer, victim);
    if (killer >= 0 && killer < MAX_PLAYERS) {
        player_stats[killer].kills++;
        award_gold(killer, 100);
    }
    if (victim >= 0 && victim < MAX_PLAYERS) player_stats[victim].deaths++;
}

void add_damage(int attacker, int amount) {
    if (attacker >= 0 && attacker < MAX_PLAYERS) player_stats[attacker].damage += amount;
}

void start_game_if_ready() {
    int all_ready = 1;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive && !player_ready[i]) all_ready = 0;
    }
    if (all_ready && player_lobby_state == 0) {
        player_lobby_state = 1;
    }
}

void init_player_stats() {
    memset(player_stats, 0, sizeof(player_stats));
}

int get_experience_for_next_level(int level) {
    // Example: exponential growth
    return 100 + (level * 50);
}

void check_level_up(int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    PlayerState* p = &players[player_id];
    while (p->experience >= get_experience_for_next_level(p->level)) {
        p->experience -= get_experience_for_next_level(p->level);
        p->level++;
        log_event("Level up: player_id=%d new_level=%d", player_id, p->level);
        // Increase stats on level up (example: +20 HP, +5 attack)
        p->hp += 20;
        p->damage += 5;
        // You can also unlock/upgrade abilities here
    }
}

void gain_experience(int player_id, int amount) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    players[player_id].experience += amount;
    check_level_up(player_id);
}

void use_ability(int player_id, int ability_slot, int target_id, float target_x, float target_y) {
    log_event("Ability used: player_id=%d ability_slot=%d target_id=%d target_x=%.2f target_y=%.2f", player_id, ability_slot, target_id, target_x, target_y);
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    PlayerState* user = &players[player_id];
    if (!user->alive) return;
    if (ability_slot < 0 || ability_slot >= NUM_ABILITIES) return;
    HeroAbility* ability = &user->abilities[ability_slot];
    int current_tick = gs.tick;
    // Cooldown check
    if (current_tick - ability->last_used < ability->cooldown) return;
    AbilityEffect* effect = &ability->effect;
    // Helper for AoE
    void apply_effect_to_target(PlayerState* target) {
        switch (effect->type) {
            case EFFECT_DAMAGE:
                if (target->alive) target->hp -= effect->magnitude;
                break;
            case EFFECT_HEAL:
                if (target->alive) target->hp += effect->magnitude;
                break;
            case EFFECT_STUN:
                // Example: set a buff with stun type
                for (int i = 0; i < MAX_BUFFS; ++i) {
                    if (!gs.buffs[i].duration) {
                        gs.buffs[i].player_id = target->id;
                        gs.buffs[i].type = EFFECT_STUN;
                        gs.buffs[i].duration = effect->duration;
                        break;
                    }
                }
                break;
            case EFFECT_BUFF:
            case EFFECT_DEBUFF:
                // Add a buff/debuff to the target
                for (int i = 0; i < MAX_BUFFS; ++i) {
                    if (!gs.buffs[i].duration) {
                        gs.buffs[i].player_id = target->id;
                        gs.buffs[i].type = effect->type;
                        gs.buffs[i].duration = effect->duration;
                        break;
                    }
                }
                break;
            default:
                break;
        }
    }
    // Targeting logic
    if (effect->type == EFFECT_AOE) {
        // Apply to all players in radius
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            if (!players[i].alive) continue;
            float dx = players[i].x - target_x;
            float dy = players[i].y - target_y;
            float dist2 = dx*dx + dy*dy;
            if (dist2 <= effect->radius * effect->radius) {
                apply_effect_to_target(&players[i]);
            }
        }
    } else if (effect->type == EFFECT_PROJECTILE) {
        // For now, treat as instant hit on target_id
        if (target_id >= 0 && target_id < MAX_PLAYERS) {
            apply_effect_to_target(&players[target_id]);
        }
        // TODO: Implement real projectile logic
    } else {
        // Single target
        if (target_id >= 0 && target_id < MAX_PLAYERS) {
            apply_effect_to_target(&players[target_id]);
        }
    }
    // Set cooldown
    ability->last_used = current_tick;
    // Broadcast result
    extern void broadcast_gamestate_to_all();
    broadcast_gamestate_to_all();
}

void scale_ability_effect(HeroAbility* ability) {
    // Example scaling: +10 magnitude per level, -2 ticks cooldown per level (min 1)
    if (!ability) return;
    int base_magnitude = ability->value;
    int base_cooldown = ability->cooldown;
    ability->effect.magnitude = base_magnitude + (ability->level - 1) * 10;
    ability->cooldown = base_cooldown - (ability->level - 1) * 2;
    if (ability->cooldown < 1) ability->cooldown = 1;
}

void upgrade_ability(int player_id, int ability_slot) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    PlayerState* p = &players[player_id];
    if (ability_slot < 0 || ability_slot >= NUM_ABILITIES) return;
    if (p->ability_points <= 0) return;
    HeroAbility* ability = &p->abilities[ability_slot];
    ability->level++;
    p->ability_points--;
    scale_ability_effect(ability);
}

int validate_movement(int player_id, float new_x, float new_y) {
    PlayerState* p = &players[player_id];
    float dx = new_x - p->x;
    float dy = new_y - p->y;
    float dist2 = dx*dx + dy*dy;
    float max_dist = MAX_MOVE_PER_TICK * MAX_MOVE_PER_TICK;
    if (dist2 > max_dist) {
        log_event("Suspicious movement: player_id=%d from=(%.2f,%.2f) to=(%.2f,%.2f) dist=%.2f", player_id, p->x, p->y, new_x, new_y, sqrtf(dist2));
        return 0; // Invalid
    }
    // TODO: check for collisions with obstacles here
    return 1; // Valid
}

int validate_ability_use(int player_id, int ability_slot, int target_id, float target_x, float target_y) {
    PlayerState* user = &players[player_id];
    if (ability_slot < 0 || ability_slot >= NUM_ABILITIES) return 0;
    HeroAbility* ability = &user->abilities[ability_slot];
    int current_tick = gs.tick;
    if (current_tick - ability->last_used < ability->cooldown) return 0; // On cooldown
    // Example: check if target is in range
    if (target_id >= 0 && target_id < MAX_PLAYERS) {
        PlayerState* target = &players[target_id];
        float dx = target->x - user->x;
        float dy = target->y - user->y;
        float dist2 = dx*dx + dy*dy;
        float max_range = 10.0f; // Example range
        if (dist2 > max_range * max_range) return 0; // Out of range
    }
    // Add more checks as needed
    return 1; // Valid
}

int validate_command_rate(int player_id, int seq, int timestamp) {
    if (seq <= last_seq[player_id]) return 0; // Out of order or duplicate
    if (timestamp - last_timestamp[player_id] < 30) return 0; // Too fast (e.g., <30ms)
    last_seq[player_id] = seq;
    last_timestamp[player_id] = timestamp;
    return 1; // Valid
}

void update_bots() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        PlayerState* bot = &players[i];
        if (!bot->alive || !bot->is_bot) continue;
        // Move forward in lane
        float target_x = (bot->team == 0) ? 100.0f : 0.0f;
        float dx = target_x - bot->x;
        float move_dist = fminf(MAX_MOVE_PER_TICK, fabsf(dx));
        if (fabsf(dx) > 0.01f) bot->x += (dx > 0 ? 1 : -1) * move_dist;
        // Use ability if enemy in range
        for (int j = 0; j < MAX_PLAYERS; ++j) {
            PlayerState* enemy = &players[j];
            if (!enemy->alive || enemy->team == bot->team || enemy->is_bot == bot->is_bot) continue;
            float dist2 = (enemy->x - bot->x) * (enemy->x - bot->x) + (enemy->y - bot->y) * (enemy->y - bot->y);
            if (dist2 < 25.0f) { // within 5 units
                use_ability(i, ABILITY_BASIC1, j, enemy->x, enemy->y);
                break;
            }
        }
    }
}

void grant_quest_rewards(int player_id, QuestOrAchievement* quest) {
    if (!quest || quest->completed) return;
    players[player_id].gold += quest->reward_gold;
    players[player_id].experience += quest->reward_exp;
    quest->completed = 1;
    // Optionally: notify player of completion
}

void update_quests_on_kill(int killer_id, int victim_id) {
    PlayerProgress* prog = &players[killer_id].progress;
    for (int i = 0; i < prog->num_quests; ++i) {
        QuestOrAchievement* q = &prog->quests[i];
        if (q->type == QUEST_TYPE_KILL_ENEMIES && !q->completed) {
            q->progress++;
            if (q->progress >= q->goal) {
                grant_quest_rewards(killer_id, q);
            }
        }
    }
}

void update_achievements_on_kill(int killer_id, int victim_id) {
    PlayerProgress* prog = &players[killer_id].progress;
    for (int i = 0; i < prog->num_achievements; ++i) {
        QuestOrAchievement* a = &prog->achievements[i];
        if (a->type == ACHIEVEMENT_TYPE_FIRST_BLOOD && !a->completed) {
            a->progress = 1;
            grant_quest_rewards(killer_id, a);
        }
        // Add more achievement logic as needed
    }
}

// Helper to record assist info
void record_assist(int victim_id, int attacker_id, int tick) {
    log_event("Assist: assister_id=%d victim_id=%d tick=%d", attacker_id, victim_id, tick);
    if (victim_id < 0 || victim_id >= MAX_PLAYERS) return;
    if (attacker_id < 0 || attacker_id >= MAX_PLAYERS) return;
    PlayerState* victim = &players[victim_id];
    victim->assist_attackers[attacker_id] = 1;
    victim->assist_times[attacker_id] = tick;
}

// Helper to clear assist info
void clear_assists(int victim_id) {
    if (victim_id < 0 || victim_id >= MAX_PLAYERS) return;
    PlayerState* victim = &players[victim_id];
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        victim->assist_attackers[i] = 0;
        victim->assist_times[i] = 0;
    }
}

// Apply stealth to a player
void apply_stealth(int player_id, int stealth_type, int duration) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    PlayerState* p = &players[player_id];
    p->stealthed = 1;
    p->stealth_type = stealth_type;
    p->stealth_timer = duration;
    // Set movement speed based on stealth type
    switch (stealth_type) {
        case STEALTH_TYPE_INVISIBLE:
            p->stealth_movement_speed = 0.8f; // Slower while invisible
            break;
        case STEALTH_TYPE_CAMOUFLAGE:
            p->stealth_movement_speed = 1.0f; // Normal speed
            break;
        case STEALTH_TYPE_SHADOW:
            p->stealth_movement_speed = 1.2f; // Faster in shadow
            break;
        default:
            p->stealth_movement_speed = 1.0f;
            break;
    }
    log_event("Buff applied: player_id=%d buff_type=stealth type=%d duration=%d", player_id, stealth_type, duration);
}

// Remove stealth from a player
void remove_stealth(int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    PlayerState* p = &players[player_id];
    p->stealthed = 0;
    p->stealth_type = STEALTH_TYPE_NONE;
    p->stealth_timer = 0;
    p->stealth_movement_speed = 1.0f;
    log_event("Buff expired: player_id=%d buff_type=stealth", player_id);
}

// Update stealth timers and break stealth on actions
void update_stealth_timers() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (!players[i].alive || !players[i].stealthed) continue;
        players[i].stealth_timer--;
        if (players[i].stealth_timer <= 0) {
            remove_stealth(i);
        }
    }
}

// Call this when a hero is damaged by a player
void damage_hero(int victim_id, int amount, int attacker_id, int tick) {
    if (victim_id < 0 || victim_id >= MAX_PLAYERS) return;
    if (attacker_id < 0 || attacker_id >= MAX_PLAYERS) return;
    players[victim_id].hp -= amount;
    record_assist(victim_id, attacker_id, tick);
    
    // Break stealth on damage
    if (STEALTH_BREAK_ON_DAMAGE && players[victim_id].stealthed) {
        remove_stealth(victim_id);
    }
    
    if (players[victim_id].hp <= 0) {
        players[victim_id].alive = 0;
        // Award assists
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            if (i == attacker_id) continue; // skip killer
            if (players[i].team == players[victim_id].team) continue; // skip same team
            if (players[victim_id].assist_attackers[i] && (tick - players[victim_id].assist_times[i] <= ASSIST_WINDOW_TICKS)) {
                player_stats[i].assists++;
                // Optionally: award gold/XP for assist here
            }
        }
        clear_assists(victim_id);
    }
}

// Break stealth when player attacks or uses ability
void break_stealth_on_action(int player_id) {
    if (STEALTH_BREAK_ON_ATTACK && player_id >= 0 && player_id < MAX_PLAYERS) {
        if (players[player_id].stealthed) {
            remove_stealth(player_id);
        }
    }
}

int load_player_stats(const char* username, PersistentPlayerStats* stats) {
    FILE* f = fopen(PLAYER_STATS_FILE, "r");
    if (!f) return 0;
    while (fscanf(f, "%31s %d %d %d %d %d %d %d %d %d %d", stats->username, &stats->player_id, &stats->total_games, &stats->total_wins, &stats->total_kills, &stats->total_deaths, &stats->total_assists, &stats->total_gold, &stats->total_exp, &stats->highest_level) == 10) {
        if (strcmp(stats->username, username) == 0) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

int save_player_stats(const PersistentPlayerStats* stats) {
    // For demo: append only (no update)
    FILE* f = fopen(PLAYER_STATS_FILE, "a");
    if (!f) return 0;
    fprintf(f, "%s %d %d %d %d %d %d %d %d %d %d\n", stats->username, stats->player_id, stats->total_games, stats->total_wins, stats->total_kills, stats->total_deaths, stats->total_assists, stats->total_gold, stats->total_exp, stats->highest_level);
    fclose(f);
    return 1;
}

void append_leaderboard_entry(const PersistentPlayerStats* stats) {
    // For demo: append only
    FILE* f = fopen(LEADERBOARD_FILE, "a");
    if (!f) return;
    fprintf(f, "%s %d %d %d %d\n", stats->username, stats->player_id, stats->total_wins, stats->total_kills, stats->total_games);
    fclose(f);
}

void record_match_result(const MatchResult* result) {
    FILE* f = fopen(MATCH_RESULTS_FILE, "a");
    if (!f) return;
    fprintf(f, "%d %d %d %d %d %d %d %d %d %d\n", result->match_id, result->player_id, result->team, result->win, result->kills, result->deaths, result->assists, result->gold, result->exp, result->level);
    fclose(f);
} 

// Check if player is in shop zone (base)
int in_shop_zone(int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return 0;
    PlayerState* p = &players[player_id];
    if (!p->alive) return 0;
    if (p->team == 0) {
        float dx = p->x - BASE_X0;
        float dy = p->y - BASE_Y0;
        return (dx*dx + dy*dy) <= (SHOP_ZONE_RADIUS * SHOP_ZONE_RADIUS);
    } else if (p->team == 1) {
        float dx = p->x - BASE_X1;
        float dy = p->y - BASE_Y1;
        return (dx*dx + dy*dy) <= (SHOP_ZONE_RADIUS * SHOP_ZONE_RADIUS);
    }
    return 0;
}

// Add item to inventory and apply stat boost
int buy_item(int player_id, int item_type) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return 0;
    PlayerState* p = &players[player_id];
    if (!in_shop_zone(player_id)) return 0;
    int cost = 0;
    switch (item_type) {
        case ITEM_TYPE_HP: cost = ITEM_COST_HP; break;
        case ITEM_TYPE_DMG: cost = ITEM_COST_DMG; break;
        case ITEM_TYPE_SPEED: cost = ITEM_COST_SPEED; break;
        default: return 0;
    }
    if (p->gold < cost) return 0;
    // Find empty slot
    int slot = -1;
    for (int i = 0; i < MAX_ITEMS; ++i) {
        if (p->items[i].type == 0) { slot = i; break; }
    }
    if (slot == -1) return 0; // Inventory full
    // Deduct gold and add item
    p->gold -= cost;
    p->items[slot].type = item_type;
    p->items[slot].value = 1;
    // Apply stat boost
    switch (item_type) {
        case ITEM_TYPE_HP: p->hp += 20; break;
        case ITEM_TYPE_DMG: p->damage += 5; break;
        case ITEM_TYPE_SPEED: /* apply speed boost elsewhere if needed */ break;
    }
    log_event("Item purchased: player_id=%d item_type=%d gold=%d", player_id, item_type, cost);
    return 1;
}

// Remove item from inventory and refund part of cost
int sell_item(int player_id, int slot) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return 0;
    PlayerState* p = &players[player_id];
    if (!in_shop_zone(player_id)) return 0;
    if (slot < 0 || slot >= MAX_ITEMS) return 0;
    int item_type = p->items[slot].type;
    if (item_type == 0) return 0;
    int refund = 0;
    switch (item_type) {
        case ITEM_TYPE_HP: refund = ITEM_COST_HP / 2; p->hp -= 20; break;
        case ITEM_TYPE_DMG: refund = ITEM_COST_DMG / 2; p->damage -= 5; break;
        case ITEM_TYPE_SPEED: refund = ITEM_COST_SPEED / 2; /* remove speed boost elsewhere if needed */ break;
        default: return 0;
    }
    p->gold += refund;
    p->items[slot].type = 0;
    p->items[slot].value = 0;
    log_event("Item sold: player_id=%d slot=%d gold=%d", player_id, slot, refund);
    return 1;
} 