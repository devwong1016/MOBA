#include "matchmaking.h"
#include "player.h"
#include "game.h"
#include <stdio.h>
#include <assert.h>

void test_elo_calculation() {
    printf("Testing ELO calculation...\n");
    
    // Test basic ELO calculation
    int elo_change = calculate_elo_change(1200, 1200, ELO_K_FACTOR);
    printf("Equal ELO (1200 vs 1200): %d\n", elo_change);
    assert(elo_change > 0 && elo_change <= ELO_K_FACTOR);
    
    // Test higher rated player vs lower rated player
    elo_change = calculate_elo_change(1400, 1200, ELO_K_FACTOR);
    printf("Higher vs Lower (1400 vs 1200): %d\n", elo_change);
    assert(elo_change < 16); // Should be small since expected
    
    // Test lower rated player vs higher rated player
    elo_change = calculate_elo_change(1200, 1400, ELO_K_FACTOR);
    printf("Lower vs Higher (1200 vs 1400): %d\n", elo_change);
    assert(elo_change > 16); // Should be large since unexpected
    
    printf("ELO calculation tests passed!\n");
}

void test_tier_division_conversion() {
    printf("Testing tier/division conversion...\n");
    
    RankTier tier;
    int division;
    
    // Test unranked
    get_tier_division_from_elo(1100, &tier, &division);
    assert(tier == RANK_UNRANKED);
    printf("ELO 1100 -> Unranked\n");
    
    // Test bronze
    get_tier_division_from_elo(1300, &tier, &division);
    assert(tier == RANK_BRONZE);
    printf("ELO 1300 -> Bronze %d\n", division);
    
    // Test silver
    get_tier_division_from_elo(1700, &tier, &division);
    assert(tier == RANK_SILVER);
    printf("ELO 1700 -> Silver %d\n", division);
    
    // Test gold
    get_tier_division_from_elo(2100, &tier, &division);
    assert(tier == RANK_GOLD);
    printf("ELO 2100 -> Gold %d\n", division);
    
    // Test reverse conversion
    int elo = get_elo_for_tier_division(RANK_SILVER, 2);
    printf("Silver 2 -> ELO %d\n", elo);
    assert(elo > 1600 && elo < 2000);
    
    printf("Tier/division conversion tests passed!\n");
}

void test_queue_management() {
    printf("Testing queue management...\n");
    
    // Initialize matchmaking
    init_matchmaking();
    
    // Add players to queue
    add_player_to_queue(0, QUEUE_SOLO_DUO);
    add_player_to_queue(1, QUEUE_SOLO_DUO);
    add_player_to_queue(2, QUEUE_SOLO_DUO);
    
    assert(queue_size == 3);
    printf("Added 3 players to queue, size: %d\n", queue_size);
    
    // Remove player from queue
    remove_player_from_queue(1);
    assert(queue_size == 2);
    printf("Removed player 1, queue size: %d\n", queue_size);
    
    // Test duplicate add
    add_player_to_queue(0, QUEUE_SOLO_DUO);
    assert(queue_size == 2); // Should not add duplicate
    printf("Tried to add duplicate player, queue size: %d\n", queue_size);
    
    printf("Queue management tests passed!\n");
}

void test_ranking_updates() {
    printf("Testing ranking updates...\n");
    
    // Initialize
    init_matchmaking();
    
    // Test placement match
    player_rankings[0].placement_matches_remaining = 10;
    player_rankings[0].wins = 8;
    player_rankings[0].losses = 1;
    
    calculate_placement_rank(0);
    printf("Player 0 placement matches remaining: %d\n", 
           player_rankings[0].placement_matches_remaining);
    
    // Complete placement
    for (int i = 0; i < 9; ++i) {
        calculate_placement_rank(0);
    }
    
    printf("Player 0 final placement: Tier %d, Division %d\n",
           player_rankings[0].tier, player_rankings[0].division);
    assert(player_rankings[0].placement_matches_remaining == 0);
    
    // Test ranking update
    int old_elo = player_rankings[0].elo;
    update_player_ranking(0, 25, 1); // Win with 25 ELO gain
    printf("Player 0 ELO: %d -> %d\n", old_elo, player_rankings[0].elo);
    assert(player_rankings[0].elo > old_elo);
    
    printf("Ranking update tests passed!\n");
}

int main() {
    printf("Starting ranked matchmaking tests...\n");
    
    test_elo_calculation();
    test_tier_division_conversion();
    test_queue_management();
    test_ranking_updates();
    
    printf("All ranked matchmaking tests passed!\n");
    return 0;
} 