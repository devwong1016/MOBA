#ifndef MATCHMAKING_H
#define MATCHMAKING_H

#include <windows.h>

#include "../../shared/include/g_protocol.h"

// Matchmaking queue
#define MAX_QUEUE_SIZE 100
#define MATCH_ACCEPT_TIMEOUT 300 // 15 seconds at 20 ticks/sec
#define MAX_MATCH_WAIT_TIME 2400 // 2 minutes

typedef struct {
    int player_id;
    QueueType queue_type;
    int queue_start_tick;
    int estimated_wait;
    int max_wait_time;
} QueuedPlayer;

typedef struct {
    int match_id;
    int team1_players[5];
    int team2_players[5];
    int team1_elo;
    int team2_elo;
    int match_start_tick;
    int accept_timeout;
    int accepted_players[10];
    int declined_players[10];
    int match_state; // 0 = waiting for accept, 1 = accepted, 2 = declined
} RankedMatch;

// Global variables
extern QueuedPlayer ranked_queue[MAX_QUEUE_SIZE];
extern int queue_size;
extern RankedMatch current_matches[MAX_QUEUE_SIZE];
extern int match_count;
extern RankedStats player_rankings[MAX_PLAYERS];
extern SeasonInfo current_season;

// Function declarations
void init_matchmaking();
void update_matchmaking();
void add_player_to_queue(int player_id, QueueType queue_type);
void remove_player_from_queue(int player_id);
void process_matchmaking();
int find_match_for_player(int player_id);
int calculate_elo_change(int winner_elo, int loser_elo, int k_factor);
void update_player_ranking(int player_id, int elo_change, int won);
void calculate_placement_rank(int player_id);
void start_new_season();
void reset_rankings_for_season();
int get_elo_for_tier_division(RankTier tier, int division);
void get_tier_division_from_elo(int elo, RankTier* tier, int* division);
int calculate_lp_change(int elo_change, int current_lp);
void broadcast_ranked_stats(int player_id);
void matchmaking_handle_ranked_queue_packet(int player_id, QueueType queue_type);
void matchmaking_handle_ranked_leave_queue_packet(int player_id);
void matchmaking_handle_ranked_accept_packet(int player_id, int match_id);
void matchmaking_handle_ranked_decline_packet(int player_id, int match_id);
void matchmaking_handle_ranked_stats_request(int player_id);

#endif // MATCHMAKING_H 