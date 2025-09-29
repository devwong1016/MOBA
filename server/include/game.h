#ifndef GAME_H
#define GAME_H

#include "../../shared/include/g_protocol.h"

extern GameStatePacket gs;
extern ReplayBuffer replay_buffer;
extern ReplayControl replay_control;
extern int game_tick_counter;

void game_tick();
int check_win_condition();
void save_game_state(int tick);
GameStatePacket* get_game_state_for_tick(int tick);
void restore_game_state(const GameStatePacket* state);
void replay_record_tick(const GameStatePacket* state);
const GameStatePacket* replay_get_state(int tick);
void replay_start_playback(int start_tick, int speed);
void replay_stop_playback();

// New function declarations for complete game loop
void init_game_state();
void sync_game_state();
void process_player_commands();
void update_lobby_state();
void start_game();
void update_vision();
void update_leaderboard();
void compute_gamestate_delta(const GameStatePacket* prev, const GameStatePacket* curr, DeltaGameStatePacket* delta);

// Helper functions for lobby state
int all_heroes_banned();
int all_heroes_picked();
int all_game_players_ready();

// Ranked matchmaking integration
void handle_ranked_game_result(int win_state);

#endif // GAME_H 