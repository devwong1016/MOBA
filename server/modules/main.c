// Minimal ENet-based MOBA server
#include "enet.h"
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "config.h"
#include "logging.h"
#include "player.h"
#include "game.h"
#include "network.h"
#include "ai.h"
#include "buffs.h"
#include "items.h"
#include "obstacle.h"
#include "neutrals.h"
#include "matchmaking.h"
#include "g_protocol.h"

extern volatile int running;
static CRITICAL_SECTION state_mutex;

DWORD WINAPI game_loop_thread(LPVOID arg) {
    (void)arg; // Mark unused
    printf("MOBA Server game loop thread started...\n");
    while (running) {
        
        game_tick();
    }
    return 0;
}

int main(int argc, char** argv) {
    if (enet_initialize() != 0) {
        fprintf(stderr, "ENet initialization failed!\n");
        return EXIT_FAILURE;
    }
    load_config("server.cfg");
    InitializeCriticalSection(&state_mutex);
    set_player_mutex(&state_mutex);
    
    // Initialize all game modules
    init_turrets();
    init_minions();
    init_player_stats();
    init_neutrals();
    init_buffs();
    init_obstacles();
    init_matchmaking();
    
    // Initialize hero definitions
    init_hero_definitions();
    
    // Initialize game state
    init_game_state();
    
    HANDLE hNet = CreateThread(NULL, 0, network_thread, NULL, 0, NULL);
    HANDLE hGame = CreateThread(NULL, 0, game_loop_thread, NULL, 0, NULL);
    printf("MOBA Server started! Press Enter to stop the server...\n");
    getchar();
    // Signal shutdown
    running = 0;
    printf("Shutting down server...\n");
    WaitForSingleObject(hNet, INFINITE);
    printf("MOBA Server network thread stopped.\n");
    WaitForSingleObject(hGame, INFINITE);
    printf("MOBA Server game thread stopped.\n");
    DeleteCriticalSection(&state_mutex);
    enet_deinitialize();
    close_log();
    return 0;
}
