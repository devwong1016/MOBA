#include "network.h"
#include "player.h"
#include <string.h>
#include "enet.h"
#include "game.h"
#include "g_protocol.h"
#include <stdio.h>
#include "logging.h"
#include "config.h"

extern GameStatePacket gs;
extern int game_tick_counter; // Use the main game tick for timing

#define MAX_COMMANDS 256
#define MAX_CLIENTS MAX_PLAYERS
static int last_sent_tick[MAX_CLIENTS] = {0};
static GameStatePacket last_sent_state[MAX_CLIENTS] = {0};

// Define the running variable that was missing
volatile int running = 1;

static PlayerCommand command_queue[MAX_COMMANDS];
static int cmd_head = 0, cmd_tail = 0;

ENetHost* server = NULL;

void enqueue_command(PlayerCommand* cmd) {
    int next = (cmd_tail + 1) % MAX_COMMANDS;
    if (next != cmd_head) {
        command_queue[cmd_tail] = *cmd;
        cmd_tail = next;
    }
}

int dequeue_command(PlayerCommand* out) {
    int found = 0;
    if (cmd_head != cmd_tail) {
        *out = command_queue[cmd_head];
        cmd_head = (cmd_head + 1) % MAX_COMMANDS;
        found = 1;
    }
    return found;
}

DWORD WINAPI network_thread(LPVOID arg) {
    (void)arg; // Mark unused parameter
    
    // Initialize ENet server
    ENetAddress address;
    address.host = ENET_HOST_ANY;
    address.port = config.port;
    
    server = enet_host_create(&address, MAX_PLAYERS, 2, 0, 0);
    if (server == NULL) {
        log_event("Failed to create ENet server on port %d", config.port);
        return 1;
    }
    
    log_event("Network server started on port %d", config.port);
    printf("Network server started on port %d\n", config.port);
    
    ENetEvent event;
    int service_result;
    
    // Main network loop
    while (running) {
        service_result = enet_host_service(server, &event, 100); // 100ms timeout instead of 1000ms
        
        if (service_result < 0) {
            log_event("Network service error: %d", service_result);
            continue;
        }
        
        if (service_result == 0) {
            // No events, continue
            continue;
        }
        
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT: {
                // New client connected
                int player_id = add_player();
                if (player_id >= 0) {
                    // Store player_id in peer data
                    event.peer->data = (void*)(intptr_t)player_id;
                    log_event("Client connected: peer=%p player_id=%d", event.peer, player_id);
                    printf("Client connected: peer=%p player_id=%d\n", event.peer, player_id);
                    
                    // Send initial game state
                    broadcast_gamestate_to_all();
                } else {
                    // Server full, disconnect
                    log_event("Server full, disconnecting peer %p", event.peer);
                    enet_peer_disconnect(event.peer, 0);
                }
                break;
            }
            
            case ENET_EVENT_TYPE_RECEIVE: {
                // Received packet
                int player_id = (int)(intptr_t)event.peer->data;
                if (player_id < 0 || player_id >= MAX_PLAYERS) {
                    log_event("Invalid player_id %d from peer %p", player_id, event.peer);
                    break;
                }
                
                // Parse packet header
                if (event.packet->dataLength < sizeof(PacketHeader)) {
                    log_event("Packet too small from player %d", player_id);
                    break;
                }
                
                PacketHeader* header = (PacketHeader*)event.packet->data;
                unsigned char* data = event.packet->data + sizeof(PacketHeader);
                int data_len = event.packet->dataLength - sizeof(PacketHeader);
                
                // Handle different packet types
                switch (header->type) {
                    case PKT_MOVE: {
                        if (data_len >= sizeof(MovePacket)) {
                            MovePacket* move = (MovePacket*)data;
                            PlayerCommand cmd = {0};
                            cmd.player_id = player_id;
                            cmd.cmd_type = 1; // Movement
                            cmd.dx = move->dx;
                            cmd.dy = move->dy;
                            cmd.seq = header->seq;
                            cmd.timestamp = header->timestamp;
                            enqueue_command(&cmd);
                        }
                        break;
                    }
                    
                    case PKT_ABILITY: {
                        if (data_len >= sizeof(AbilityPacket)) {
                            AbilityPacket* ability = (AbilityPacket*)data;
                            PlayerCommand cmd = {0};
                            cmd.player_id = player_id;
                            cmd.cmd_type = 2; // Ability use
                            cmd.seq = header->seq;
                            cmd.timestamp = header->timestamp;
                            // Additional ability data would be parsed here
                            enqueue_command(&cmd);
                        }
                        break;
                    }
                    
                    case PKT_HERO_BAN: {
                        if (data_len >= sizeof(HeroBanPacket)) {
                            HeroBanPacket* ban = (HeroBanPacket*)data;
                            handle_hero_ban_packet(player_id, ban->hero_id);
                        }
                        break;
                    }
                    
                    case PKT_HERO_PICK: {
                        if (data_len >= sizeof(HeroPickPacket)) {
                            HeroPickPacket* pick = (HeroPickPacket*)data;
                            handle_hero_pick_packet(player_id, pick->hero_id);
                        }
                        break;
                    }
                    
                    case PKT_ABILITY_UPGRADE: {
                        if (data_len >= sizeof(AbilityUpgradePacket)) {
                            AbilityUpgradePacket* upgrade = (AbilityUpgradePacket*)data;
                            handle_ability_upgrade_packet(player_id, upgrade->ability_slot);
                        }
                        break;
                    }
                    
                    case PKT_LOBBY_JOIN: {
                        if (data_len >= sizeof(LobbyJoinPacket)) {
                            LobbyJoinPacket* join = (LobbyJoinPacket*)data;
                            handle_lobby_join_packet(player_id, join->username, join->is_spectator);
                        }
                        break;
                    }
                    
                    case PKT_LOBBY_LEAVE: {
                        handle_lobby_leave_packet(player_id);
                        break;
                    }
                    
                    case PKT_LOBBY_READY: {
                        if (data_len >= sizeof(LobbyReadyPacket)) {
                            LobbyReadyPacket* ready = (LobbyReadyPacket*)data;
                            handle_lobby_ready_packet(player_id, ready->ready);
                        }
                        break;
                    }
                    
                    case PKT_LOBBY_CHAT: {
                        if (data_len >= sizeof(LobbyChatPacket)) {
                            LobbyChatPacket* chat = (LobbyChatPacket*)data;
                            handle_lobby_chat_packet(player_id, chat->message);
                        }
                        break;
                    }
                    
                    case PKT_RANKED_QUEUE: {
                        if (data_len >= sizeof(RankedQueuePacket)) {
                            RankedQueuePacket* queue = (RankedQueuePacket*)data;
                            handle_ranked_queue_packet(player_id, queue->queue_type);
                        }
                        break;
                    }
                    
                    case PKT_RANKED_LEAVE_QUEUE: {
                        handle_ranked_leave_queue_packet(player_id);
                        break;
                    }
                    
                    default:
                        log_event("Unknown packet type %d from player %d", header->type, player_id);
                        break;
                }
                
                // Clean up packet
                enet_packet_destroy(event.packet);
                break;
            }
            
            case ENET_EVENT_TYPE_DISCONNECT: {
                // Client disconnected
                int player_id = (int)(intptr_t)event.peer->data;
                log_event("Client disconnected: peer=%p player_id=%d", event.peer, player_id);
                printf("Client disconnected: peer=%p player_id=%d\n", event.peer, player_id);
                
                if (player_id >= 0 && player_id < MAX_PLAYERS) {
                    handle_player_disconnect(player_id);
                    remove_player(player_id);
                }
                
                // Reset peer data
                event.peer->data = NULL;
                break;
            }
            
            case ENET_EVENT_TYPE_NONE:
                // No event
                break;
        }
    }
    
    // Cleanup
    if (server) {
        printf("Destroying server...\n");
        enet_host_destroy(server);
        server = NULL;
    }
    
    log_event("Network thread stopped");
    printf("Network thread stopped\n");
    return 0;
}

void handle_hero_ban_packet(int player_id, int hero_id) {
    // Check if already banned
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        if (gs.banned_heroes[i] == hero_id) return; // Already banned
    }
    // Add to banned list
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        if (gs.banned_heroes[i] == -1) {
            gs.banned_heroes[i] = hero_id;
            break;
        }
    }
    broadcast_gamestate_to_all();
    // Advance lobby state if all bans are done
    int all_banned = 1;
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        if (gs.banned_heroes[i] == -1) all_banned = 0;
    }
    if (all_banned) {
        gs.lobby_state = LOBBY_STATE_PICK;
        broadcast_gamestate_to_all();
    }
}

void handle_hero_pick_packet(int player_id, int hero_id) {
    // Check if already picked or banned
    for (int i = 0; i < MAX_BANNED_HEROES; ++i) {
        if (gs.banned_heroes[i] == hero_id) return; // Banned
    }
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (gs.players[i].hero_id == hero_id) return; // Already picked
    }
    // Assign hero to player
    gs.players[player_id].hero_id = hero_id;
    // Initialize stats from hero definition
    gs.players[player_id].hp = hero_definitions[hero_id].base_hp;
    gs.players[player_id].damage = hero_definitions[hero_id].base_attack;
    gs.players[player_id].level = 1;
    gs.players[player_id].experience = 0;
    memcpy(gs.players[player_id].abilities, hero_definitions[hero_id].abilities, sizeof(HeroAbility) * NUM_ABILITIES);
    broadcast_gamestate_to_all();
    // Advance lobby state if all picks are done
    int all_picked = 1;
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (gs.players[i].alive && gs.players[i].hero_id < 0) all_picked = 0;
    }
    if (all_picked) {
        gs.lobby_state = LOBBY_STATE_READY;
        broadcast_gamestate_to_all();
    }
}

void handle_ability_upgrade_packet(int player_id, int ability_slot) {
    upgrade_ability(player_id, ability_slot);
    broadcast_gamestate_to_all();
}

void handle_skin_select_packet(int player_id, int skin_id, int cosmetic_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    gs.players[player_id].skin_id = skin_id;
    gs.players[player_id].cosmetic_id = cosmetic_id;
    broadcast_gamestate_to_all();
}

void broadcast_gamestate_to_all() {
    if (server == NULL) return;
    
    unsigned char buffer[4096 * 8]; // Large enough for full game state
    
    for (size_t i = 0; i < server->peerCount; ++i) {
        ENetPeer* peer = &server->peers[i];
        if (peer->state != ENET_PEER_STATE_CONNECTED) continue;
        int client_id = (int)i;
        int send_full = 0;
        // If this is the first packet or a resync is needed, send full state
        if (last_sent_tick[client_id] == 0 || gs.tick < last_sent_tick[client_id]) {
            send_full = 1;
        }
        size_t len = 0;
        if (send_full) {
            len = pack_gamestate(&gs, buffer, sizeof(buffer));
            last_sent_state[client_id] = gs;
            last_sent_tick[client_id] = gs.tick;
            // Use PKT_STATE (full state)
            if (len > 0) {
                ENetPacket* pkt = enet_packet_create(buffer, len, ENET_PACKET_FLAG_RELIABLE);
                if (pkt) {
                    enet_peer_send(peer, 0, pkt);
                    enet_packet_destroy(pkt);
                }
            }
        } else {
            // Send delta
            DeltaGameStatePacket delta = {0};
            compute_gamestate_delta(&last_sent_state[client_id], &gs, &delta);
            len = pack_gamestate_delta(&delta, buffer, sizeof(buffer));
            last_sent_state[client_id] = gs;
            last_sent_tick[client_id] = gs.tick;
            // Use PKT_STATE_DELTA
            if (len > 0) {
                ENetPacket* pkt = enet_packet_create(buffer, len, ENET_PACKET_FLAG_RELIABLE);
                if (pkt) {
                    enet_peer_send(peer, 0, pkt);
                    enet_packet_destroy(pkt);
                }
            }
        }
    }
}

// Spectator and replay support (stubs/minimal logic)
void handle_spectator_join_packet(int spectator_id, int follow_player_id, int team_restricted) {
    // Add spectator to a list, set follow/camera mode, etc.
    // For now, just log or stub
}

void handle_spectator_leave_packet(int spectator_id) {
    // Remove spectator from list
    // For now, just log or stub
}

void handle_replay_control_packet(int spectator_id, int command, int target_tick) {
    // Control replay playback for this spectator
    // For now, just log or stub
}

void send_replay_data_packet(int spectator_id, int tick) {
    // Send replay data for the given tick to the spectator
    // For now, just log or stub
}

// Server-side lobby state
static LobbyPlayerState lobby_players[MAX_PLAYERS] = {0};
static int lobby_num_players = 0;
static int lobby_state = 0; // 0=waiting, 1=ready, 2=starting
static char lobby_chat[MAX_LOBBY_CHAT][64] = {0};
static int lobby_chat_count = 0;
static int lobby_countdown = 0; // Countdown in ticks (e.g., 100 = 5 seconds at 20 tps)
static int host_player_id = -1;
static GameSettings lobby_settings = {0};

// Helper: find player in lobby by id
static int find_lobby_player(int player_id) {
    for (int i = 0; i < lobby_num_players; ++i) {
        if (lobby_players[i].player_id == player_id) return i;
    }
    return -1;
}

// Helper: find player in lobby by username
static int find_lobby_player_by_username(const char* username) {
    for (int i = 0; i < lobby_num_players; ++i) {
        if (strncmp(lobby_players[i].username, username, MAX_USERNAME_LEN) == 0) return i;
    }
    return -1;
}

// Helper: count players on a team (ignore spectators)
static int count_team(int team) {
    int count = 0;
    for (int i = 0; i < lobby_num_players; ++i) {
        if (!lobby_players[i].is_spectator && lobby_players[i].team == team) count++;
    }
    return count;
}

// Helper: check if teams are balanced (difference <= 1)
static int teams_balanced() {
    int t0 = count_team(0);
    int t1 = count_team(1);
    return (abs(t0 - t1) <= 1);
}

// Helper: find team with fewer players (0 or 1)
static int team_with_fewer() {
    int t0 = count_team(0);
    int t1 = count_team(1);
    return (t0 <= t1) ? 0 : 1;
}

// Helper: check if all players are ready (ignore spectators)
int all_lobby_players_ready() {
    int found_player = 0;
    for (int i = 0; i < lobby_num_players; ++i) {
        if (lobby_players[i].is_spectator) continue;
        found_player = 1;
        if (!lobby_players[i].ready) return 0;
    }
    return found_player;
}

// Call this after any lobby change
static void try_auto_start_game() {
    if (lobby_state == 0 && all_lobby_players_ready() && teams_balanced()) {
        lobby_state = 2; // starting
        lobby_countdown = 100; // 5 seconds at 20 tps
        broadcast_lobby_state();
        printf("All players ready and teams balanced. Starting countdown!\n");
    }
}

// Call this periodically (e.g., from main loop or a timer)
void lobby_tick() {
    if (lobby_state == 2) { // starting
        // If teams become unbalanced or someone unreadies, cancel countdown
        if (!all_lobby_players_ready() || !teams_balanced()) {
            lobby_state = 0;
            lobby_countdown = 0;
            broadcast_lobby_state();
            printf("Countdown cancelled: not all ready or teams unbalanced.\n");
            return;
        }
        if (lobby_countdown > 0) {
            lobby_countdown--;
            if (lobby_countdown % 20 == 0) broadcast_lobby_state(); // Update every second
            if (lobby_countdown == 0) {
                // Start the game!
                printf("Countdown finished. Starting game!\n");
                // Call start_game() or set a flag for the main loop
                // lobby_state = 3; // in-game, if you want
            }
        }
    }
}

// Broadcast lobby state to all clients
void broadcast_lobby_state() {
    LobbyStatePacket pkt = {0};
    for (int i = 0; i < lobby_num_players; ++i) {
        pkt.players[i] = lobby_players[i];
    }
    pkt.num_players = lobby_num_players;
    pkt.state = lobby_state;
    for (int i = 0; i < lobby_chat_count && i < MAX_LOBBY_CHAT; ++i) {
        strncpy(pkt.chat[i], lobby_chat[i], 64);
    }
    pkt.chat_count = lobby_chat_count;
    pkt.host_player_id = host_player_id;
    pkt.settings = lobby_settings;
    unsigned char buffer[1024];
    size_t len = sizeof(pkt); // For now, send raw struct
    ENetPacket* enet_pkt = enet_packet_create(buffer, len, ENET_PACKET_FLAG_RELIABLE);
    memcpy(buffer, &pkt, len);
    for (size_t i = 0; i < server->peerCount; ++i) {
        ENetPeer* peer = &server->peers[i];
        if (peer->state == ENET_PEER_STATE_CONNECTED) {
            enet_peer_send(peer, 0, enet_pkt);
        }
    }
    enet_packet_destroy(enet_pkt);
}

void handle_lobby_settings_packet(int host_id, const GameSettings* new_settings) {
    if (host_id != host_player_id) return; // Only host can change settings
    // Optionally validate settings here (e.g., max_players range, valid map_id, etc.)
    lobby_settings = *new_settings;
    broadcast_lobby_state();
}

// Join as player or spectator, with rejoin/resume support
void handle_lobby_join_packet(int player_id, const char* username, int is_spectator) {
    int idx = find_lobby_player(player_id);
    if (idx == -1) idx = find_lobby_player_by_username(username);
    if (idx != -1) {
        // Rejoin: restore previous state
        lobby_players[idx].player_id = player_id; // Update to new session ID if needed
        lobby_players[idx].is_spectator = is_spectator;
        lobby_players[idx].last_active_tick = game_tick_counter;
        broadcast_lobby_state();
        return;
    }
    if (lobby_num_players >= MAX_PLAYERS) return;
    LobbyPlayerState* p = &lobby_players[lobby_num_players++];
    p->player_id = player_id;
    strncpy(p->username, username, MAX_USERNAME_LEN-1);
    p->is_spectator = is_spectator;
    p->last_active_tick = game_tick_counter;
    if (is_spectator) {
        p->team = LOBBY_TEAM_NONE;
        p->ready = 0;
    } else {
        p->team = team_with_fewer();
        p->ready = 0;
    }
    // If this is the first player, make them host
    if (host_player_id == -1 && !is_spectator) {
        host_player_id = player_id;
    }
    broadcast_lobby_state();
}

// Call this periodically (e.g., from main loop)
void lobby_timeout_tick() {
    int i = 0;
    while (i < lobby_num_players) {
        int inactive_ticks = game_tick_counter - lobby_players[i].last_active_tick;
        if (inactive_ticks > 1200) { // 60 seconds at 20 tps
            // Remove inactive player
            handle_lobby_leave_packet(lobby_players[i].player_id);
            // Do not increment i, as the array has shifted
        } else {
            i++;
        }
    }
}

void handle_lobby_leave_packet(int player_id) {
    int idx = find_lobby_player(player_id);
    if (idx == -1) return;
    int was_host = (lobby_players[idx].player_id == host_player_id);
    for (int i = idx; i < lobby_num_players-1; ++i) {
        lobby_players[i] = lobby_players[i+1];
    }
    lobby_num_players--;
    // If host left, transfer host to next eligible player
    if (was_host) {
        host_player_id = -1;
        for (int i = 0; i < lobby_num_players; ++i) {
            if (!lobby_players[i].is_spectator) {
                host_player_id = lobby_players[i].player_id;
                break;
            }
        }
    }
    broadcast_lobby_state();
}

void handle_lobby_ready_packet(int player_id, int ready) {
    int idx = find_lobby_player(player_id);
    if (idx == -1) return;
    lobby_players[idx].ready = ready;
    broadcast_lobby_state();
    try_auto_start_game();
}

void handle_lobby_team_select_packet(int player_id, int team) {
    int idx = find_lobby_player(player_id);
    if (idx == -1) return;
    int current_team = lobby_players[idx].team;
    if (team == current_team) return; // No change
    int t0 = count_team(0);
    int t1 = count_team(1);
    if (team == 0 && t0 >= (MAX_PLAYERS/2)) return; // Team 0 full
    if (team == 1 && t1 >= (MAX_PLAYERS/2)) return; // Team 1 full
    lobby_players[idx].team = team;
    if (!teams_balanced()) {
        lobby_players[idx].team = current_team;
        return;
    }
    broadcast_lobby_state();
    try_auto_start_game();
}

void handle_lobby_chat_packet(int player_id, const char* message) {
    log_event("Chat: player_id=%d message=%s", player_id, message);
    // Add message to lobby chat
    if (lobby_chat_count < MAX_PLAYERS) {
        strncpy(lobby_chat[lobby_chat_count], message, 63);
        lobby_chat[lobby_chat_count][63] = '\0';
        lobby_chat_count++;
    }
    // Broadcast chat to all lobby players
    broadcast_gamestate_to_all();
}

// Ranked matchmaking packet handlers - stub implementations
void handle_ranked_queue_packet(int player_id, QueueType queue_type) {
    // TODO: Implement ranked queue logic
    log_event("Ranked queue request: player_id=%d queue_type=%d", player_id, queue_type);
}

void handle_ranked_leave_queue_packet(int player_id) {
    // TODO: Implement ranked leave queue logic
    log_event("Ranked leave queue: player_id=%d", player_id);
}

void handle_ranked_accept_packet(int player_id, int match_id) {
    // TODO: Implement ranked accept logic
    log_event("Ranked accept: player_id=%d match_id=%d", player_id, match_id);
}

void handle_ranked_decline_packet(int player_id, int match_id) {
    // TODO: Implement ranked decline logic
    log_event("Ranked decline: player_id=%d match_id=%d", player_id, match_id);
}

void handle_ranked_stats_request(int player_id) {
    // TODO: Implement ranked stats request logic
    log_event("Ranked stats request: player_id=%d", player_id);
}

void handle_lobby_kick_packet(int host_id, int target_id, const char* reason) {
    // Only the host can kick
    if (host_id != host_player_id) return;
    int idx = find_lobby_player(target_id);
    if (idx == -1) return;
    // Remove the target player
    handle_lobby_leave_packet(target_id);
    // Optionally, broadcast a chat message about the kick
    if (lobby_chat_count < MAX_LOBBY_CHAT) {
        snprintf(lobby_chat[lobby_chat_count++], 64, "Player %d was kicked by host. %s", target_id, reason ? reason : "");
    }
    broadcast_lobby_state();
} 

// In-game rejoin support
void handle_ingame_rejoin(int player_id, const char* username) {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (gs.players[i].id == player_id /* or match by username if needed */) {
            gs.players[i].disconnected = 0;
            gs.players[i].last_active_tick = game_tick_counter;
            printf("Player %d rejoined the game.\n", player_id);
            return;
        }
    }
}

// Call this on disconnect (e.g., when ENet peer disconnects)
void handle_player_disconnect(int player_id) {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (gs.players[i].id == player_id) {
            gs.players[i].disconnected = 1;
            gs.players[i].last_active_tick = game_tick_counter;
            log_event("Player disconnected: id=%d", player_id);
            printf("Player %d disconnected from the game.\n", player_id);
            return;
        }
    }
} 

// Call this periodically (e.g., from main loop)
void player_timeout_tick() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        if (gs.players[i].disconnected) {
            int inactive_ticks = game_tick_counter - gs.players[i].last_active_tick;
            if (inactive_ticks > 6000) { // 5 minutes at 20 tps
                // Remove player from game (mark as not alive, or clean up state)
                gs.players[i].alive = 0;
                printf("Player %d removed from game after disconnect timeout.\n", gs.players[i].id);
            }
        }
    }
} 