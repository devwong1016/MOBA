#ifndef NETWORK_H
#define NETWORK_H

#include <winsock2.h>

#include "../../shared/include/enet.h"
#include "../../shared/include/g_protocol.h"

extern ENetHost* server;
extern volatile int running;


void enqueue_command(PlayerCommand* cmd);
int dequeue_command(PlayerCommand* out);
DWORD WINAPI network_thread(LPVOID arg);
void handle_hero_ban_packet(int player_id, int hero_id);
void handle_hero_pick_packet(int player_id, int hero_id);
void broadcast_gamestate_to_all();
void handle_ability_upgrade_packet(int player_id, int ability_slot);
void handle_skin_select_packet(int player_id, int skin_id, int cosmetic_id);
void handle_spectator_join_packet(int spectator_id, int follow_player_id, int team_restricted);
void handle_spectator_leave_packet(int spectator_id);
void handle_replay_control_packet(int spectator_id, int command, int target_tick);
void send_replay_data_packet(int spectator_id, int tick);
void handle_lobby_join_packet(int player_id, const char* username, int is_spectator);
void handle_lobby_leave_packet(int player_id);
void handle_lobby_ready_packet(int player_id, int ready);
void handle_lobby_team_select_packet(int player_id, int team);
void handle_lobby_chat_packet(int player_id, const char* message);
void broadcast_lobby_state();

// Player management
void handle_player_disconnect(int player_id);

// Ranked matchmaking packet handlers
void handle_ranked_queue_packet(int player_id, QueueType queue_type);
void handle_ranked_leave_queue_packet(int player_id);
void handle_ranked_accept_packet(int player_id, int match_id);
void handle_ranked_decline_packet(int player_id, int match_id);
void handle_ranked_stats_request(int player_id);

#endif // NETWORK_H 