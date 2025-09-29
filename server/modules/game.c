#include "game.h"
#include "player.h"
#include "ai.h"
#include "buffs.h"
#include "items.h"
#include "obstacle.h"
#include "network.h"
#include "neutrals.h"
#include "matchmaking.h"
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include "g_protocol.h"
#include "logging.h"

bool validate_command_rate(int player_id, int seq, int timestamp);
bool validate_movement(int player_id, float x, float y);
bool validate_ability_use(int player_id, int ability_slot, int target_id, float target_x, float target_y);

MinionState g_minions[MAX_MINIONS];
TurretState g_turrets[MAX_TURRETS];
NeutralCreep g_neutrals[MAX_NEUTRALS];
Buff g_buffs[MAX_BUFFS];

GameStatePacket gs = {0};
#define STATE_HISTORY 64
static GameStatePacket state_history[STATE_HISTORY];
static int state_history_head = 0;

// Game state variables
int game_tick_counter = 0;
static int minion_spawn_timer = 0;
static int neutral_respawn_timer = 0;
static int lobby_timer = 0;
static int match_id = 0;



// Save the current game state to the history buffer
void save_game_state(int tick) {
    gs.tick = tick;
    state_history[state_history_head] = gs;
    state_history_head = (state_history_head + 1) % STATE_HISTORY;
}

// Find the game state for a given tick (returns pointer or NULL if not found)
GameStatePacket* get_game_state_for_tick(int tick) {
    for (int i = 0; i < STATE_HISTORY; ++i) {
        int idx = (state_history_head - 1 - i + STATE_HISTORY) % STATE_HISTORY;
        if (state_history[idx].tick == tick) {
            return &state_history[idx];
        }
    }
    return NULL;
}

// Restore the game state to a previous tick
void restore_game_state(const GameStatePacket* state) {
    if (state) {
        gs = *state;
    }
}

int check_win_condition() {
    int t0_alive = 0, t1_alive = 0;
    for (int t = 0; t < MAX_TURRETS; ++t) {
        if (gs.turrets[t].alive) {
            if (gs.turrets[t].team == 0) t0_alive = 1;
            if (gs.turrets[t].team == 1) t1_alive = 1;
        }
    }
    if (!t0_alive && !t1_alive) return 3; // draw
    if (!t0_alive) return 2; // team 1 wins
    if (!t1_alive) return 1; // team 0 wins
    return 0; // ongoing
}

// Initialize game state
void init_game_state() {
    log_event("Game state initialized");
    memset(&gs, 0, sizeof(gs));
    gs.lobby_state = LOBBY_STATE_WAITING;
    gs.win_state = 0;
    gs.tick = 0;
    
    // Initialize banned heroes array
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        gs.banned_heroes[i] = -1;
    }
    
    // Initialize team selection
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        gs.team_selection[i] = -1;
    }
    
    // Initialize vision mask
    for (int team = 0; team < 2; ++team) {
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                gs.vision[team][y][x] = 1; // Full vision for demo
            }
        }
    }
    
    // Copy player states to game state
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        gs.players[i] = players[i];
    }
    
    // Copy minion states
    for (int i = 0; i < MAX_MINIONS; ++i) {
        gs.minions[i] = g_minions[i];
    }
    
    // Copy turret states
    for (int i = 0; i < MAX_TURRETS; ++i) {
        gs.turrets[i] = g_turrets[i];
    }
    
    // Copy neutral states
    for (int i = 0; i < MAX_NEUTRALS; ++i) {
        gs.neutrals[i] = g_neutrals[i];
    }
    
    // Copy buff states
    for (int i = 0; i < MAX_BUFFS; ++i) {
        gs.buffs[i] = g_buffs[i];
    }
}

// Update game state from module states
void sync_game_state() {
    // Copy player states to game state
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        gs.players[i] = players[i];
    }
    
    // Copy minion states
    for (int i = 0; i < MAX_MINIONS; ++i) {
        gs.minions[i] = g_minions[i];
    }
    
    // Copy turret states
    for (int i = 0; i < MAX_TURRETS; ++i) {
        gs.turrets[i] = g_turrets[i];
    }
    
    // Copy neutral states
    for (int i = 0; i < MAX_NEUTRALS; ++i) {
        gs.neutrals[i] = g_neutrals[i];
    }
    
    // Copy buff states
    for (int i = 0; i < MAX_BUFFS; ++i) {
        gs.buffs[i] = g_buffs[i];
    }
}

// Process player commands from network
void process_player_commands() {
    PlayerCommand cmd;
    while (dequeue_command(&cmd)) {
        if (cmd.player_id < 0 || cmd.player_id >= MAX_PLAYERS) continue;
        
        // Validate command rate limiting
        if (!validate_command_rate(cmd.player_id, cmd.seq, cmd.timestamp)) {
            continue; // Skip invalid commands
        }
        
        if (cmd.cmd_type == 1) { // Movement
            float new_x = players[cmd.player_id].x + cmd.dx;
            float new_y = players[cmd.player_id].y + cmd.dy;
            
            if (validate_movement(cmd.player_id, new_x, new_y)) {
                players[cmd.player_id].x = new_x;
                players[cmd.player_id].y = new_y;
            }
        } else if (cmd.cmd_type == 2) { // Ability use
            // Parse ability parameters from cmd (would need to extend PlayerCommand)
            // For now, use default values
            int ability_slot = 0; // Would come from packet
            int target_id = -1;   // Would come from packet
            float target_x = players[cmd.player_id].x; // Would come from packet
            float target_y = players[cmd.player_id].y; // Would come from packet
            
            if (validate_ability_use(cmd.player_id, ability_slot, target_id, target_x, target_y)) {
                use_ability(cmd.player_id, ability_slot, target_id, target_x, target_y);
            }
        }
    }
}

// Update lobby state and handle transitions
void update_lobby_state() {
    if (gs.lobby_state == LOBBY_STATE_WAITING) {
        // Check if enough players joined
        int player_count = 0;
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            if (players[i].alive) player_count++;
        }
        
        if (player_count >= 2) { // Minimum 2 players to start
            gs.lobby_state = LOBBY_STATE_BAN;
            lobby_timer = 0;
        }
    } else if (gs.lobby_state == LOBBY_STATE_BAN) {
        lobby_timer++;
        // Auto-advance after 30 seconds or when all bans are done
        if (lobby_timer > 600 || all_heroes_banned()) { // 30 seconds at 20 ticks/sec
            gs.lobby_state = LOBBY_STATE_PICK;
            lobby_timer = 0;
        }
    } else if (gs.lobby_state == LOBBY_STATE_PICK) {
        lobby_timer++;
        // Auto-advance after 60 seconds or when all picks are done
        if (lobby_timer > 1200 || all_heroes_picked()) { // 60 seconds
            gs.lobby_state = LOBBY_STATE_READY;
            lobby_timer = 0;
        }
    } else if (gs.lobby_state == LOBBY_STATE_READY) {
        lobby_timer++;
        // Start game after 10 seconds or when all players ready
        if (lobby_timer > 200 || all_game_players_ready()) { // 10 seconds
            start_game();
        }
    }
}

// Helper functions for lobby state
int all_heroes_banned() {
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        if (gs.banned_heroes[i] == -1) return 0;
    }
    return 1;
}

int all_heroes_picked() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive && players[i].hero_id < 0) return 0;
    }
    return 1;
}

int all_game_players_ready() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive && !player_ready[i]) return 0;
    }
    return 1;
}

// Start the actual game
void start_game() {
    log_event("Game started: match_id=%d", match_id);
    gs.lobby_state = LOBBY_STATE_IN_GAME;
    game_tick_counter = 0;
    minion_spawn_timer = 0;
    neutral_respawn_timer = 0;
    match_id++;
    
    // Initialize all players for the game
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive) {
            respawn_player(i);
            // Apply hero stats
            if (players[i].hero_id >= 0) {
                players[i].hp = hero_definitions[players[i].hero_id].base_hp;
                players[i].damage = hero_definitions[players[i].hero_id].base_attack;
                players[i].level = 1;
                players[i].experience = 0;
                players[i].ability_points = 0;
            }
        }
    }
    
    // Spawn initial minions
    spawn_minions_for_all_lanes();
    
    printf("Game started! Match ID: %d\n", match_id);
}

// Update vision/fog of war
void update_vision() {
    // Clear vision for both teams
    memset(gs.vision, 0, sizeof(gs.vision));
    const float player_vision_radius = 8.0f;
    const float minion_vision_radius = 4.0f;
    const float turret_vision_radius = 7.0f;
    const float shadow_vision_radius = 3.0f; // Reduced vision for shadow stealth
    
    // Player vision
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (!players[i].alive) continue;
        int team = players[i].team;
        if (team < 0 || team > 1) continue;
        float px = players[i].x;
        float py = players[i].y;
        
        // Determine vision radius based on stealth type
        float vision_radius = player_vision_radius;
        if (players[i].stealthed) {
            switch (players[i].stealth_type) {
                case STEALTH_TYPE_INVISIBLE:
                    vision_radius = 0.0f; // No vision while invisible
                    break;
                case STEALTH_TYPE_CAMOUFLAGE:
                    vision_radius = player_vision_radius; // Normal vision
                    break;
                case STEALTH_TYPE_SHADOW:
                    vision_radius = shadow_vision_radius; // Reduced vision
                    break;
            }
        }
        
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                float cx = (float)x + 0.5f;
                float cy = (float)y + 0.5f;
                float dx = cx - px;
                float dy = cy - py;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= vision_radius * vision_radius) {
                    // Handle different stealth types for visibility
                    if (players[i].stealthed) {
                        switch (players[i].stealth_type) {
                            case STEALTH_TYPE_INVISIBLE:
                                // Only visible to own team, unless revealed by turret
                                if (team == 0) {
                                    gs.vision[team][y][x] = 1;
                                }
                                break;
                            case STEALTH_TYPE_CAMOUFLAGE:
                                // Visible but not targetable (always visible to own team)
                                gs.vision[team][y][x] = 1;
                                break;
                            case STEALTH_TYPE_SHADOW:
                                // Partially visible (reduced radius, visible to own team)
                                gs.vision[team][y][x] = 1;
                                break;
                        }
                    } else {
                        // Normal visibility
                        gs.vision[team][y][x] = 1;
                    }
                }
            }
        }
    }
    // Minion vision
    for (int m = 0; m < MAX_MINIONS; ++m) {
        if (!g_minions[m].alive) continue;
        int team = g_minions[m].team;
        if (team < 0 || team > 1) continue;
        float mx = g_minions[m].x;
        float my = g_minions[m].y;
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                float cx = (float)x + 0.5f;
                float cy = (float)y + 0.5f;
                float dx = cx - mx;
                float dy = cy - my;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= minion_vision_radius * minion_vision_radius) {
                    gs.vision[team][y][x] = 1;
                }
            }
        }
    }
    // Turret vision
    for (int t = 0; t < MAX_TURRETS; ++t) {
        if (!g_turrets[t].alive) continue;
        int team = g_turrets[t].team;
        if (team < 0 || team > 1) continue;
        float tx = g_turrets[t].x;
        float ty = g_turrets[t].y;
        for (int y = 0; y < MAP_HEIGHT; ++y) {
            for (int x = 0; x < MAP_WIDTH; ++x) {
                float cx = (float)x + 0.5f;
                float cy = (float)y + 0.5f;
                float dx = cx - tx;
                float dy = cy - ty;
                float dist2 = dx*dx + dy*dy;
                if (dist2 <= turret_vision_radius * turret_vision_radius) {
                    gs.vision[team][y][x] = 1;
                }
            }
        }
    }
    // Reveal stealthed players if within enemy turret vision
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (!players[i].alive || !players[i].stealthed) continue;
        int enemy_team = 1 - players[i].team;
        float px = players[i].x;
        float py = players[i].y;
        for (int t = 0; t < MAX_TURRETS; ++t) {
            if (!g_turrets[t].alive || g_turrets[t].team != enemy_team) continue;
            float tx = g_turrets[t].x;
            float ty = g_turrets[t].y;
            float dx = px - tx;
            float dy = py - ty;
            float dist2 = dx*dx + dy*dy;
            if (dist2 <= turret_vision_radius * turret_vision_radius) {
                int cell_x = (int)px;
                int cell_y = (int)py;
                if (cell_x >= 0 && cell_x < MAP_WIDTH && cell_y >= 0 && cell_y < MAP_HEIGHT) {
                    gs.vision[enemy_team][cell_y][cell_x] = 1;
                }
            }
        }
    }
}

// Update leaderboard
void update_leaderboard() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive) {
            gs.leaderboard[i].player_id = i;
            gs.leaderboard[i].kills = player_stats[i].kills;
            gs.leaderboard[i].deaths = player_stats[i].deaths;
            gs.leaderboard[i].assists = player_stats[i].assists;
            gs.leaderboard[i].damage = player_stats[i].damage;
        }
    }
}

// Main game tick function
void game_tick() {
    // Update tick counter
   
    game_tick_counter++;
    gs.tick = game_tick_counter;
    
    // Update ranked matchmaking
    update_matchmaking();
    
    // Process lobby state
    if (gs.lobby_state < LOBBY_STATE_IN_GAME) {
        
        update_lobby_state();
        
        sync_game_state();
        
        broadcast_gamestate_to_all();
        return;
    }
    printf("Updated lobby state...\n");
    // Process player commands
    process_player_commands();
    printf("Processed player commands...\n");
    // Update bots
    update_bots();
    printf("Updated bots...\n");
    // Update minions
    update_minions();
    printf("Updated minions...\n");
    // Update turrets
    update_turrets();
    printf("Updated turrets...\n");
    // Update neutral creeps
    update_neutrals();
    printf("Updated neutrals...\n");
    // Update buffs
    update_buffs();
    printf("Updated buffs...\n");
    // Update stealth timers
    update_stealth_timers();
    
    // Spawn minions periodically
    minion_spawn_timer++;
    if (minion_spawn_timer >= MINION_SPAWN_INTERVAL) {
        spawn_minions_for_all_lanes();
        minion_spawn_timer = 0;
    }
    
    // Respawn neutral creeps
    neutral_respawn_timer++;
    if (neutral_respawn_timer >= 1200) { // 60 seconds
        init_neutrals(); // Respawn all neutrals
        neutral_respawn_timer = 0;
    }
    
    // Check for player deaths and respawns
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive && players[i].hp <= 0) {
            players[i].alive = 0;
            // Respawn after 5 seconds
            if (game_tick_counter % 100 == 0) { // 5 seconds at 20 ticks/sec
                respawn_player(i);
            }
        }
    }
    
    // Check win condition
    int win_state = check_win_condition();
    if (win_state > 0) {
        gs.win_state = win_state;
        
        // Handle ranked game results
        handle_ranked_game_result(win_state);
        
        // End game logic here
        printf("Game ended! Winner: %s\n", 
               win_state == 1 ? "Team 0" : 
               win_state == 2 ? "Team 1" : "Draw");
        
        // Record match results
        for (int i = 0; i < MAX_PLAYERS; ++i) {
            if (players[i].alive) {
                MatchResult result = {
                    .match_id = match_id,
                    .player_id = i,
                    .team = players[i].team,
                    .win = (win_state == players[i].team + 1),
                    .kills = player_stats[i].kills,
                    .deaths = player_stats[i].deaths,
                    .assists = player_stats[i].assists,
                    .gold = players[i].gold,
                    .exp = players[i].experience,
                    .level = players[i].level
                };
                record_match_result(&result);
            }
        }
        
        // Reset for next game
        gs.lobby_state = LOBBY_STATE_WAITING;
        init_game_state();
    }
    
    // Update vision
    update_vision();
    
    // Update leaderboard
    update_leaderboard();
    
    // Sync game state
    sync_game_state();
    
    // Save state for replay/lag compensation
    save_game_state(game_tick_counter);
    
    // Record for replay
    replay_record_tick(&gs);
    
    // Broadcast to all clients
    broadcast_gamestate_to_all();
    
    // Sleep to maintain tick rate
    Sleep(50); // 20 ticks per second
}

// Replay game state forward from a given tick to the current tick
void replay_game_state_forward(int from_tick, int to_tick) {
    // TODO: Implement actual replay logic for all game elements
    // For now, this is a stub
}

// Process a command with lag compensation
void process_command_with_lag_compensation(PlayerCommand* cmd, int current_tick) {
    if (cmd->tick < current_tick) {
        GameStatePacket* old_state = get_game_state_for_tick(cmd->tick);
        if (old_state) {
            GameStatePacket backup = gs;
            restore_game_state(old_state);
            // TODO: Apply the command to the rewound state
            // (e.g., move player, use ability, etc.)
            // ...
            replay_game_state_forward(cmd->tick, current_tick);
            gs = backup; // Restore backup after simulation
        }
    } else {
        // TODO: Apply the command to the current state
        // ...
    }
} 

ReplayBuffer replay_buffer = {0};
ReplayControl replay_control = {0};

void replay_record_tick(const GameStatePacket* state) {
    replay_buffer.states[replay_buffer.head] = *state;
    replay_buffer.head = (replay_buffer.head + 1) % REPLAY_MAX_TICKS;
    if (replay_buffer.size < REPLAY_MAX_TICKS) replay_buffer.size++;
}

const GameStatePacket* replay_get_state(int tick) {
    if (replay_buffer.size == 0) return NULL;
    int idx = (replay_buffer.head - replay_buffer.size + tick + REPLAY_MAX_TICKS) % REPLAY_MAX_TICKS;
    if (tick < 0 || tick >= replay_buffer.size) return NULL;
    return &replay_buffer.states[idx];
}

void replay_start_playback(int start_tick, int speed) {
    replay_control.is_playing = 1;
    replay_control.current_tick = start_tick;
    replay_control.speed = speed;
}

void replay_stop_playback() {
    replay_control.is_playing = 0;
} 

// Compute the delta between two GameStatePacket structs
void compute_gamestate_delta(const GameStatePacket* prev, const GameStatePacket* curr, DeltaGameStatePacket* delta) {
    delta->tick = curr->tick;
    delta->num_players = 0;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        const PlayerState* p0 = &prev->players[i];
        const PlayerState* p1 = &curr->players[i];
        int changed = 0;
        DeltaPlayerState d = {0};
        d.id = i;
        // Position
        if (p0->x != p1->x || p0->y != p1->y) {
            changed |= 1;
            d.x = p1->x;
            d.y = p1->y;
        }
        // HP
        if (p0->hp != p1->hp) {
            changed |= 2;
            d.hp = p1->hp;
        }
        // Gold
        if (p0->gold != p1->gold) {
            changed |= 4;
            d.gold = p1->gold;
        }
        // Damage
        if (p0->damage != p1->damage) {
            changed |= 8;
            d.damage = p1->damage;
        }
        // Level
        if (p0->level != p1->level) {
            changed |= 16;
            d.level = p1->level;
        }
        // (Add more fields as needed)
        if (changed) {
            d.changed_fields = changed;
            delta->players[delta->num_players++] = d;
        }
    }
    // Minion deltas
    delta->num_minions = 0;
    for (int i = 0; i < MAX_MINIONS; ++i) {
        const MinionState* m0 = &prev->minions[i];
        const MinionState* m1 = &curr->minions[i];
        int changed = 0;
        DeltaMinionState d = {0};
        d.id = i;
        // Position
        if (m0->x != m1->x || m0->y != m1->y) {
            changed |= 1;
            d.x = m1->x;
            d.y = m1->y;
        }
        // HP
        if (m0->hp != m1->hp) {
            changed |= 2;
            d.hp = m1->hp;
        }
        // Alive
        if (m0->alive != m1->alive) {
            changed |= 4;
            d.alive = m1->alive;
        }
        // (Add more fields as needed)
        if (changed) {
            d.changed_fields = changed;
            delta->minions[delta->num_minions++] = d;
        }
    }
    // Turret deltas
    delta->num_turrets = 0;
    for (int i = 0; i < MAX_TURRETS; ++i) {
        const TurretState* t0 = &prev->turrets[i];
        const TurretState* t1 = &curr->turrets[i];
        int changed = 0;
        DeltaTurretState d = {0};
        d.id = i;
        // Position
        if (t0->x != t1->x || t0->y != t1->y) {
            changed |= 1;
            d.x = t1->x;
            d.y = t1->y;
        }
        // HP
        if (t0->hp != t1->hp) {
            changed |= 2;
            d.hp = t1->hp;
        }
        // Alive
        if (t0->alive != t1->alive) {
            changed |= 4;
            d.alive = t1->alive;
        }
        // (Add more fields as needed)
        if (changed) {
            d.changed_fields = changed;
            delta->turrets[delta->num_turrets++] = d;
        }
    }
} 

// Handle ranked game results
void handle_ranked_game_result(int win_state) {
    log_event("Game ended: match_id=%d win_state=%d", match_id, win_state);
    extern RankedStats player_rankings[MAX_PLAYERS];
    extern PlayerStats player_stats[MAX_PLAYERS];
    extern int calculate_elo_change(int winner_elo, int loser_elo, int k_factor);
    extern void update_player_ranking(int player_id, int elo_change, int won);
    extern void calculate_placement_rank(int player_id);
    
    if (win_state == 0) return; // No winner (draw or ongoing)
    
    int winning_team = win_state - 1; // 0 or 1
    int losing_team = 1 - winning_team;
    
    // Calculate team ELOs
    int team0_elo = 0, team1_elo = 0;
    int team0_count = 0, team1_count = 0;
    
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive) {
            if (players[i].team == 0) {
                team0_elo += player_rankings[i].elo;
                team0_count++;
            } else if (players[i].team == 1) {
                team1_elo += player_rankings[i].elo;
                team1_count++;
            }
        }
    }
    
    if (team0_count > 0) team0_elo /= team0_count;
    if (team1_count > 0) team1_elo /= team1_count;
    
    // Calculate ELO change
    int k_factor = ELO_K_FACTOR;
    int elo_change = calculate_elo_change(
        winning_team == 0 ? team0_elo : team1_elo,
        winning_team == 0 ? team1_elo : team0_elo,
        k_factor
    );
    
    // Update all players' rankings
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (players[i].alive) {
            int won = (players[i].team == winning_team);
            
            // Use placement K-factor for placement matches
            if (player_rankings[i].placement_matches_remaining > 0) {
                k_factor = ELO_K_FACTOR_PLACEMENT;
                elo_change = calculate_elo_change(
                    winning_team == 0 ? team0_elo : team1_elo,
                    winning_team == 0 ? team1_elo : team0_elo,
                    k_factor
                );
            }
            
            update_player_ranking(i, elo_change, won);
            
            // Handle placement matches
            if (player_rankings[i].placement_matches_remaining > 0) {
                calculate_placement_rank(i);
            }
        }
    }
    
    printf("Ranked game result: Team %d wins, ELO change: %d\n", winning_team, elo_change);
} 