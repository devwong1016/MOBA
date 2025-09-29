#include "matchmaking.h"
#include "player.h"
#include "network.h"
#include "game.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include "g_protocol.h"

// Global variables
QueuedPlayer ranked_queue[MAX_QUEUE_SIZE] = {0};
int queue_size = 0;
RankedMatch current_matches[MAX_QUEUE_SIZE] = {0};
int match_count = 0;
RankedStats player_rankings[MAX_PLAYERS] = {0};
SeasonInfo current_season = {0};
static int next_match_id = 1;

// ELO rating system constants
#define BASE_ELO 1200
#define ELO_RANGE_PER_TIER 400
#define LP_PER_WIN 20
#define LP_PER_LOSS 15

void init_matchmaking() {
    memset(ranked_queue, 0, sizeof(ranked_queue));
    memset(current_matches, 0, sizeof(current_matches));
    memset(player_rankings, 0, sizeof(player_rankings));
    queue_size = 0;
    match_count = 0;
    
    // Initialize current season
    current_season.season_number = 1;
    strcpy(current_season.season_name, "Season 1");
    current_season.start_date = 1640995200; // Example start date
    current_season.end_date = 1672531200;   // Example end date
    current_season.is_active = 1;
    
    // Initialize player rankings
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        player_rankings[i].player_id = i;
        player_rankings[i].tier = RANK_UNRANKED;
        player_rankings[i].division = 0;
        player_rankings[i].lp = 0;
        player_rankings[i].elo = BASE_ELO;
        player_rankings[i].wins = 0;
        player_rankings[i].losses = 0;
        player_rankings[i].placement_matches_remaining = PLACEMENT_MATCHES;
        player_rankings[i].season = current_season.season_number;
        player_rankings[i].peak_tier = RANK_UNRANKED;
        player_rankings[i].peak_division = 0;
    }
    
    printf("Ranked matchmaking system initialized\n");
}

void update_matchmaking() {
    // Process matchmaking every few ticks
    static int matchmaking_timer = 0;
    matchmaking_timer++;
    
    if (matchmaking_timer >= 10) { // Every 0.5 seconds
        process_matchmaking();
        matchmaking_timer = 0;
    }
    
    // Update queue wait times
    for (int i = 0; i < queue_size; ++i) {
        int wait_time = gs.tick - ranked_queue[i].queue_start_tick;
        ranked_queue[i].estimated_wait = wait_time;
        
        // Remove players who have waited too long
        if (wait_time > MAX_MATCH_WAIT_TIME) {
            remove_player_from_queue(ranked_queue[i].player_id);
            i--; // Adjust index after removal
        }
    }
    
    // Update match accept timeouts
    for (int i = 0; i < match_count; ++i) {
        if (current_matches[i].match_state == 0) { // Waiting for accept
            int elapsed = gs.tick - current_matches[i].match_start_tick;
            if (elapsed > MATCH_ACCEPT_TIMEOUT) {
                // Timeout - decline match
                current_matches[i].match_state = 2;
                // Return players to queue
                for (int j = 0; j < 10; ++j) {
                    if (current_matches[i].team1_players[j] >= 0) {
                        add_player_to_queue(current_matches[i].team1_players[j], QUEUE_SOLO_DUO);
                    }
                    if (current_matches[i].team2_players[j] >= 0) {
                        add_player_to_queue(current_matches[i].team2_players[j], QUEUE_SOLO_DUO);
                    }
                }
            }
        }
    }
}

void add_player_to_queue(int player_id, QueueType queue_type) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    
    // Check if player is already in queue
    for (int i = 0; i < queue_size; ++i) {
        if (ranked_queue[i].player_id == player_id) {
            return; // Already in queue
        }
    }
    
    if (queue_size >= MAX_QUEUE_SIZE) return;
    
    ranked_queue[queue_size].player_id = player_id;
    ranked_queue[queue_size].queue_type = queue_type;
    ranked_queue[queue_size].queue_start_tick = gs.tick;
    ranked_queue[queue_size].estimated_wait = 0;
    ranked_queue[queue_size].max_wait_time = MAX_MATCH_WAIT_TIME;
    
    queue_size++;
    
    printf("Player %d joined ranked queue (type: %d)\n", player_id, queue_type);
}

void remove_player_from_queue(int player_id) {
    for (int i = 0; i < queue_size; ++i) {
        if (ranked_queue[i].player_id == player_id) {
            // Shift remaining players
            for (int j = i; j < queue_size - 1; ++j) {
                ranked_queue[j] = ranked_queue[j + 1];
            }
            queue_size--;
            printf("Player %d left ranked queue\n", player_id);
            return;
        }
    }
}

void process_matchmaking() {
    if (queue_size < 10) return; // Need at least 10 players for a match
    
    // Sort queue by ELO for better matching
    for (int i = 0; i < queue_size - 1; ++i) {
        for (int j = i + 1; j < queue_size; ++j) {
            if (player_rankings[ranked_queue[i].player_id].elo > 
                player_rankings[ranked_queue[j].player_id].elo) {
                QueuedPlayer temp = ranked_queue[i];
                ranked_queue[i] = ranked_queue[j];
                ranked_queue[j] = temp;
            }
        }
    }
    
    // Try to form matches
    for (int i = 0; i < queue_size - 9; i += 10) {
        if (i + 9 >= queue_size) break;
        
        // Check if these 10 players can form a balanced match
        int team1_elo = 0, team2_elo = 0;
        int team1_count = 0, team2_count = 0;
        
        // Simple team assignment: first 5 vs last 5
        for (int j = 0; j < 5; ++j) {
            int player_id = ranked_queue[i + j].player_id;
            team1_elo += player_rankings[player_id].elo;
            team1_count++;
        }
        for (int j = 5; j < 10; ++j) {
            int player_id = ranked_queue[i + j].player_id;
            team2_elo += player_rankings[player_id].elo;
            team2_count++;
        }
        
        if (team1_count == 5 && team2_count == 5) {
            team1_elo /= 5;
            team2_elo /= 5;
            
            // Check if teams are reasonably balanced (within 200 ELO)
            if (abs(team1_elo - team2_elo) <= 200) {
                // Create match
                RankedMatch* match = &current_matches[match_count];
                match->match_id = next_match_id++;
                match->match_start_tick = gs.tick;
                match->accept_timeout = MATCH_ACCEPT_TIMEOUT;
                match->match_state = 0; // Waiting for accept
                match->team1_elo = team1_elo;
                match->team2_elo = team2_elo;
                
                // Assign players to teams
                for (int j = 0; j < 5; ++j) {
                    match->team1_players[j] = ranked_queue[i + j].player_id;
                    match->team2_players[j] = ranked_queue[i + 5 + j].player_id;
                    match->accepted_players[j] = 0;
                    match->accepted_players[j + 5] = 0;
                    match->declined_players[j] = 0;
                    match->declined_players[j + 5] = 0;
                }
                
                // Remove players from queue
                for (int j = 0; j < 10; ++j) {
                    remove_player_from_queue(ranked_queue[i].player_id);
                }
                
                // Send match found packets to all players
                for (int j = 0; j < 10; ++j) {
                    int player_id = (j < 5) ? match->team1_players[j] : match->team2_players[j - 5];
                    // TODO: Send RankedMatchFoundPacket to player
                    printf("Match %d found for player %d\n", match->match_id, player_id);
                }
                
                match_count++;
                printf("Created ranked match %d (Team1 ELO: %d, Team2 ELO: %d)\n", 
                       match->match_id, team1_elo, team2_elo);
            }
        }
    }
}

int calculate_elo_change(int winner_elo, int loser_elo, int k_factor) {
    double expected_winner = 1.0 / (1.0 + pow(10.0, (loser_elo - winner_elo) / 400.0));
    double expected_loser = 1.0 - expected_winner;
    
    int elo_change = (int)(k_factor * (1.0 - expected_winner));
    return elo_change;
}

void update_player_ranking(int player_id, int elo_change, int won) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    
    RankedStats* stats = &player_rankings[player_id];
    
    // Store old values for result packet
    int old_elo = stats->elo;
    RankTier old_tier = stats->tier;
    int old_division = stats->division;
    
    // Update ELO
    if (won) {
        stats->elo += elo_change;
        stats->wins++;
    } else {
        stats->elo -= elo_change;
        stats->losses++;
    }
    
    // Update tier and division
    get_tier_division_from_elo(stats->elo, &stats->tier, &stats->division);
    
    // Update peak tier if improved
    if (stats->tier > stats->peak_tier || 
        (stats->tier == stats->peak_tier && stats->division < stats->peak_division)) {
        stats->peak_tier = stats->tier;
        stats->peak_division = stats->division;
    }
    
    // Calculate LP change
    int lp_change = calculate_lp_change(elo_change, stats->lp);
    if (won) {
        stats->lp += lp_change;
    } else {
        stats->lp -= lp_change;
    }
    
    // Ensure LP stays within bounds
    if (stats->lp > 100) stats->lp = 100;
    if (stats->lp < 0) stats->lp = 0;
    
    // Create result packet
    RankedResultPacket result = {
        .player_id = player_id,
        .old_elo = old_elo,
        .new_elo = stats->elo,
        .elo_change = won ? elo_change : -elo_change,
        .old_tier = old_tier,
        .old_division = old_division,
        .new_tier = stats->tier,
        .new_division = stats->division,
        .lp_change = won ? lp_change : -lp_change,
        .placement_matches_remaining = stats->placement_matches_remaining
    };
    
    // TODO: Send result packet to player
    printf("Player %d ranking updated: ELO %d->%d, Tier %d->%d, LP %d->%d\n",
           player_id, old_elo, stats->elo, old_tier, stats->tier, 
           stats->lp - lp_change, stats->lp);
}

void calculate_placement_rank(int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    
    RankedStats* stats = &player_rankings[player_id];
    
    if (stats->placement_matches_remaining > 0) {
        stats->placement_matches_remaining--;
        
        // Calculate placement rank based on wins/losses ratio
        if (stats->placement_matches_remaining == 0) {
            double win_rate = (double)stats->wins / (stats->wins + stats->losses);
            
            if (win_rate >= 0.8) {
                stats->tier = RANK_GOLD;
                stats->division = 2;
            } else if (win_rate >= 0.6) {
                stats->tier = RANK_SILVER;
                stats->division = 2;
            } else if (win_rate >= 0.4) {
                stats->tier = RANK_BRONZE;
                stats->division = 2;
            } else {
                stats->tier = RANK_BRONZE;
                stats->division = 4;
            }
            
            stats->elo = get_elo_for_tier_division(stats->tier, stats->division);
            stats->lp = 50; // Start at middle LP
            
            printf("Player %d placement complete: Tier %d, Division %d\n", 
                   player_id, stats->tier, stats->division);
        }
    }
}

int get_elo_for_tier_division(RankTier tier, int division) {
    if (tier == RANK_UNRANKED) return BASE_ELO;
    
    int base_elo = BASE_ELO + (tier - 1) * ELO_RANGE_PER_TIER;
    int division_offset = (RANK_DIVISIONS - division) * (ELO_RANGE_PER_TIER / RANK_DIVISIONS);
    
    return base_elo + division_offset;
}

void get_tier_division_from_elo(int elo, RankTier* tier, int* division) {
    if (elo < BASE_ELO) {
        *tier = RANK_UNRANKED;
        *division = 0;
        return;
    }
    
    int elo_above_base = elo - BASE_ELO;
    *tier = (RankTier)(1 + (elo_above_base / ELO_RANGE_PER_TIER));
    
    if (*tier > RANK_GRANDMASTER) {
        *tier = RANK_GRANDMASTER;
    }
    
    int elo_in_tier = elo_above_base % ELO_RANGE_PER_TIER;
    *division = RANK_DIVISIONS - (elo_in_tier / (ELO_RANGE_PER_TIER / RANK_DIVISIONS));
    
    if (*division < 1) *division = 1;
    if (*division > RANK_DIVISIONS) *division = RANK_DIVISIONS;
}

int calculate_lp_change(int elo_change, int current_lp) {
    // Base LP change
    int base_lp = (elo_change > 0) ? LP_PER_WIN : LP_PER_LOSS;
    
    // Adjust based on ELO difference
    if (abs(elo_change) > 20) {
        base_lp += 5; // Bonus for beating higher ranked players
    } else if (abs(elo_change) < 10) {
        base_lp -= 5; // Penalty for beating lower ranked players
    }
    
    return base_lp;
}

void start_new_season() {
    current_season.season_number++;
    sprintf(current_season.season_name, "Season %d", current_season.season_number);
    current_season.start_date = (int)time(NULL);
    current_season.is_active = 1;
    
    reset_rankings_for_season();
    printf("New season started: %s\n", current_season.season_name);
}

void reset_rankings_for_season() {
    for (int i = 0; i < MAX_PLAYERS; ++i) {
        player_rankings[i].season = current_season.season_number;
        player_rankings[i].placement_matches_remaining = PLACEMENT_MATCHES;
        player_rankings[i].tier = RANK_UNRANKED;
        player_rankings[i].division = 0;
        player_rankings[i].lp = 0;
        player_rankings[i].wins = 0;
        player_rankings[i].losses = 0;
        player_rankings[i].peak_tier = RANK_UNRANKED;
        player_rankings[i].peak_division = 0;
        // Keep ELO but reset other stats
    }
}

void broadcast_ranked_stats(int player_id) {
    if (player_id < 0 || player_id >= MAX_PLAYERS) return;
    
    // TODO: Send RankedStats packet to player
    RankedStats* stats = &player_rankings[player_id];
    printf("Broadcasting ranked stats for player %d: Tier %d, Division %d, LP %d, ELO %d\n",
           player_id, stats->tier, stats->division, stats->lp, stats->elo);
}

// Packet handlers
void matchmaking_handle_ranked_queue_packet(int player_id, QueueType queue_type) {
    add_player_to_queue(player_id, queue_type);
}

void matchmaking_handle_ranked_leave_queue_packet(int player_id) {
    remove_player_from_queue(player_id);
}

void matchmaking_handle_ranked_accept_packet(int player_id, int match_id) {
    // Find match and mark player as accepted
    for (int i = 0; i < match_count; ++i) {
        if (current_matches[i].match_id == match_id) {
            // Find player in match
            for (int j = 0; j < 10; ++j) {
                if (current_matches[i].team1_players[j] == player_id ||
                    current_matches[i].team2_players[j] == player_id) {
                    current_matches[i].accepted_players[j] = 1;
                    
                    // Check if all players accepted
                    int all_accepted = 1;
                    for (int k = 0; k < 10; ++k) {
                        if (current_matches[i].team1_players[k] >= 0 && 
                            !current_matches[i].accepted_players[k]) {
                            all_accepted = 0;
                        }
                    }
                    
                    if (all_accepted) {
                        current_matches[i].match_state = 1; // Accepted
                        printf("Match %d accepted by all players\n", match_id);
                        // TODO: Start the actual game
                    }
                    return;
                }
            }
        }
    }
}

void matchmaking_handle_ranked_decline_packet(int player_id, int match_id) {
    // Find match and mark player as declined
    for (int i = 0; i < match_count; ++i) {
        if (current_matches[i].match_id == match_id) {
            current_matches[i].match_state = 2; // Declined
            // Return all players to queue
            for (int j = 0; j < 10; ++j) {
                if (current_matches[i].team1_players[j] >= 0) {
                    add_player_to_queue(current_matches[i].team1_players[j], QUEUE_SOLO_DUO);
                }
                if (current_matches[i].team2_players[j] >= 0) {
                    add_player_to_queue(current_matches[i].team2_players[j], QUEUE_SOLO_DUO);
                }
            }
            printf("Match %d declined by player %d\n", match_id, player_id);
            return;
        }
    }
}

void matchmaking_handle_ranked_stats_request(int player_id) {
    broadcast_ranked_stats(player_id);
} 