#ifndef PLAYER_H
#define PLAYER_H

#include <windows.h>
#include "../../shared/include/g_protocol.h"

extern PlayerState players[MAX_PLAYERS];
extern int player_count;
extern int player_ready[MAX_PLAYERS];
extern int team_selection[MAX_PLAYERS];
extern int player_lobby_state;
extern PlayerStats player_stats[MAX_PLAYERS];
static CRITICAL_SECTION* state_mutex_ptr = NULL;


void init_player_stats();
int add_player();
void remove_player(int id);
void respawn_player(int pid);
void add_kill(int killer, int victim);
void add_damage(int attacker, int amount);
void award_gold(int player_id, int amount);
void start_game_if_ready();
void set_player_mutex(CRITICAL_SECTION* mutex);
void gain_experience(int player_id, int amount);
void check_level_up(int player_id);
int get_experience_for_next_level(int level);
void use_ability(int player_id, int ability_slot, int target_id, float target_x, float target_y);
void upgrade_ability(int player_id, int ability_slot);
void scale_ability_effect(HeroAbility* ability);
void update_quests_on_kill(int killer_id, int victim_id);
void update_achievements_on_kill(int killer_id, int victim_id);
void grant_quest_rewards(int player_id, QuestOrAchievement* quest);
int load_player_stats(const char* username, PersistentPlayerStats* stats);
int save_player_stats(const PersistentPlayerStats* stats);
void append_leaderboard_entry(const PersistentPlayerStats* stats);
void record_match_result(const MatchResult* result);
void update_bots();
void update_stealth_timers();
int buy_item(int player_id, int item_type);
void apply_stealth(int player_id, int stealth_type, int duration);
void break_stealth_on_action(int player_id);
void clear_assists(int victim_id);
void damage_hero(int victim_id, int amount, int attacker_id, int tick);
int in_shop_zone(int player_id);
void record_assist(int victim_id, int attacker_id, int tick);
void remove_stealth(int player_id);
int sell_item(int player_id, int slot);

#endif // PLAYER_H 