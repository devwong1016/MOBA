#ifndef PROTOCOL_H
#define PROTOCOL_H
#include <stddef.h>
//
// =================== GAME CONSTANTS ===================
//
#define MAX_PLAYERS 16
#define TICK_RATE 20
#define CMD_BUF 128
#define CHAT_MSG_LEN 64
#define MAX_ITEMS 4
#define MAX_HEROES 16
#define MAX_BANNED_HEROES 4
#define MAX_SKINS 16
#define MAX_COSMETICS 16
#define MAX_TURRETS 8
#define MAX_MINIONS 32
#define MAX_OBSTACLES 16
#define MAX_LEADERBOARD 8
#define MAX_NEUTRALS 8
#define MAX_BUFFS 16
#define BUFF_DURATION 120 // ticks (6 seconds at 20 ticks/sec)
#define MAP_WIDTH 32
#define MAP_HEIGHT 32
#define REPLAY_MAX_TICKS 4096
#define MAX_EVENTS 16
#define MAX_QUESTS 16
#define MAX_ACHIEVEMENTS 32
#define MAX_USERNAME_LEN 32
#define MAX_LEADERBOARD_ENTRIES 100
#define MAX_MATCH_RESULTS 1000
#define MAX_LOBBY_PLAYERS 16
#define MAX_LOBBY_CHAT 32
#define LOBBY_TEAM_NONE -1
//
// =================== ITEM CONSTANTS ===================
//
#define ITEM_TYPE_HP 1
#define ITEM_COST_HP 50
#define ITEM_TYPE_DMG 2
#define ITEM_COST_DMG 75
#define ITEM_TYPE_SPEED 3
#define ITEM_COST_SPEED 100
//
// =================== ABILITY CONSTANTS ===================
//
#define ABILITY_COOLDOWN_ATTACK 20
#define ABILITY_COOLDOWN_HEAL 40
#define ABILITY_COOLDOWN_DASH 30
#define ABILITY_ATTACK_RANGE 6.0f
#define ABILITY_ATTACK_DAMAGE 25
#define ABILITY_HEAL_AMOUNT 20
#define ABILITY_DASH_DIST 10.0f
#define ABILITY_ULTRA 0
#define ABILITY_BASIC1 1
#define ABILITY_BASIC2 2
#define ABILITY_PASSIVE 3
#define NUM_ABILITIES 4
#define ABILITY_ATTACK 1
#define ABILITY_HEAL 2
#define ABILITY_DASH 3
#define ABILITY_SPECIAL 4
//
// =================== MINION CONSTANTS ===================
//
#define MINION_SPAWN_INTERVAL 60 // ticks
#define MINION_MOVE_SPEED 0.5f
#define MINION_ATTACK_RANGE 2.0f
#define MINION_ATTACK_DAMAGE 5
#define MINION_ATTACK_COOLDOWN 10
#define MINION_HP 40
//
// =================== TURRET CONSTANTS ===================
//
#define TURRET_ATTACK_RANGE 8.0f
#define TURRET_ATTACK_DAMAGE 15
#define TURRET_ATTACK_COOLDOWN 15
//
// =================== LOBBY STATE CONSTANTS ===================
//
#define LOBBY_STATE_WAITING 0
#define LOBBY_STATE_BAN 1
#define LOBBY_STATE_PICK 2
#define LOBBY_STATE_READY 3
#define LOBBY_STATE_IN_GAME 4
//
// =================== PACKET TYPES ===================
//
typedef enum {
    PKT_JOIN = 1,
    PKT_STATE,
    PKT_COMMAND,
    PKT_CHAT,
    PKT_SHOP,
    PKT_SPECTATE,
    PKT_LOBBY,
    PKT_TEAM_SELECT,
    PKT_START,
    PKT_MOVE = 9,
    PKT_ABILITY = 10,
    PKT_HERO_SELECT = 11,
    PKT_HERO_PICK = 12,
    PKT_HERO_BAN = 13,
    PKT_ABILITY_UPGRADE = 14,
    PKT_STATE_DELTA = 15,
    PKT_RANKED_QUEUE = 16,
    PKT_RANKED_LEAVE_QUEUE = 17,
    PKT_RANKED_ACCEPT = 18,
    PKT_RANKED_DECLINE = 19,
    PKT_RANKED_STATS = 20,
    PKT_SKIN_SELECT = 21,
    PKT_SPECTATOR_JOIN = 22,
    PKT_SPECTATOR_LEAVE = 23,
    PKT_REPLAY_CONTROL = 24,
    PKT_REPLAY_DATA = 25,
    PKT_LOBBY_JOIN = 30,
    PKT_LOBBY_LEAVE = 31,
    PKT_LOBBY_READY = 32,
    PKT_LOBBY_TEAM_SELECT = 33,
    PKT_LOBBY_CHAT = 34,
    PKT_LOBBY_KICK = 35,
    PKT_LOBBY_SETTINGS = 36
} PacketType;
//
// =================== ENUMS ===================
//
typedef enum {
    EFFECT_NONE = 0,
    EFFECT_DAMAGE = 1,
    EFFECT_HEAL = 2,
    EFFECT_BUFF = 3,
    EFFECT_DEBUFF = 4,
    EFFECT_AOE = 5,
    EFFECT_STUN = 6,
    EFFECT_PROJECTILE = 7,
    // Add more as needed
} AbilityEffectType;

typedef enum {
    HERO_WARRIOR = 0,
    HERO_MAGE = 1,
    HERO_ARCHER = 2,
    // Add more hero types as needed
} HeroType;

typedef enum {
    SKIN_DEFAULT = 0,
    SKIN_RED = 1,
    SKIN_BLUE = 2,
    // ...
} SkinId;

typedef enum {
    COSMETIC_NONE = 0,
    COSMETIC_HAT = 1,
    COSMETIC_EMOTE = 2,
    // ...
} CosmeticId;

typedef enum {
    RANK_UNRANKED = 0,
    RANK_BRONZE = 1,
    RANK_SILVER = 2,
    RANK_GOLD = 3,
    RANK_PLATINUM = 4,
    RANK_DIAMOND = 5,
    RANK_MASTER = 6,
    RANK_GRANDMASTER = 7
} RankTier;

typedef enum {
    QUEUE_SOLO_DUO = 0,
    QUEUE_FLEX = 1,
    QUEUE_PLACEMENT = 2
} QueueType;

// Packet header structure for all network packets
typedef struct {
    PacketType type;      // Type of packet
    int seq;             // Sequence number for ordering
    int timestamp;       // Client timestamp when packet was sent
    int size;           // Size of packet data (excluding header)
} PacketHeader;

// Example player state
typedef struct {
    int id;
    int type;
    int value;
} Item;

// Ability slots
#define ABILITY_ULTRA 0
#define ABILITY_BASIC1 1
#define ABILITY_BASIC2 2
#define ABILITY_PASSIVE 3
#define NUM_ABILITIES 4

// Ability effect types

typedef struct {
    AbilityEffectType type;
    int magnitude;      // Amount of damage, heal, etc.
    int duration;       // Duration in ticks (for buffs/debuffs/stuns)
    float radius;       // Area of effect (for AoE)
    int target_type;    // 0 = enemy, 1 = ally, 2 = self, etc.
    int extra;          // For custom effect data (e.g., slow %, projectile speed)
} AbilityEffect;

// Extend HeroAbility to include an effect
typedef struct {
    int type;      // Ability type (e.g., ABILITY_ATTACK, ABILITY_HEAL, etc.)
    int cooldown;  // Cooldown in ticks
    int last_used; // Last used tick
    int value;     // Power, heal amount, etc.
    AbilityEffect effect;
    int level;     // Ability level for upgrades
} HeroAbility;

// Hero types
#define MAX_HEROES 16
#define MAX_BANNED_HEROES 4

// Lobby state constants
#define LOBBY_STATE_WAITING 0
#define LOBBY_STATE_BAN 1
#define LOBBY_STATE_PICK 2
#define LOBBY_STATE_READY 3
#define LOBBY_STATE_IN_GAME 4


typedef struct {
    int base_hp;
    int base_attack;
    int base_defense;
    int base_speed;
    // Add more stats as needed
    HeroAbility abilities[NUM_ABILITIES];
} HeroStats;

extern HeroStats hero_definitions[MAX_HEROES];

void init_hero_definitions();

// Example skin/cosmetic IDs
// Event/Quest/Achievement struct
typedef struct {
    int type;
    char description[64];
    int progress;
    int goal;
    int completed;
    int reward_gold;
    int reward_exp;
} QuestOrAchievement;

typedef struct {
    QuestOrAchievement quests[MAX_QUESTS];
    QuestOrAchievement achievements[MAX_ACHIEVEMENTS];
    int num_quests;
    int num_achievements;
} PlayerProgress;

typedef struct {
    int id;
    float x, y;
    int hp;
    int team;
    int lane; // 0, 1, 2 for 3 lanes
    int alive;
    int gold;
    int damage;
    Item items[MAX_ITEMS];
    int is_spectator;
    HeroAbility abilities[NUM_ABILITIES]; // 0: ultra, 1: basic1, 2: basic2, 3: passive
    int hero_id;    // Index into hero_definitions
    int level;      // Hero level
    int experience; // Hero experience points
    int ability_points; // Points available for ability upgrades
    int is_bot;     // 1 if this player is a bot, 0 if human
    PlayerProgress progress; // Quests and achievements
    int skin_id;    // Player's selected skin
    int cosmetic_id; // Player's selected cosmetic
    int disconnected; // 1 if disconnected, 0 if active
    int last_active_tick; // For disconnect timeout
    int assist_attackers[MAX_PLAYERS];      // Player IDs who recently damaged this hero
    int assist_times[MAX_PLAYERS];
    int stealthed; // 1 if stealthed, 0 if visible
    int stealth_type; // Type of stealth (STEALTH_TYPE_*)
    int stealth_timer; // Ticks remaining for stealth
    float stealth_movement_speed; // Movement speed multiplier while stealthed
} PlayerState;

// Example turret state
typedef struct {
    int id;
    float x, y;
    int hp;
    int team;
    int lane; // 0, 1, 2 for 3 lanes
    int alive;
} TurretState;

// Example game state
typedef struct {
    int id;
    float x, y;
    int hp;
    int team;
    int lane; // 0, 1, 2 for 3 lanes
    int alive;
    int last_attacker_id;
} MinionState;

#define MAX_OBSTACLES 16

typedef struct {
    int id;
    float x, y, w, h;
} Obstacle;

#define MAX_LEADERBOARD 8

typedef struct {
    int player_id;
    int kills;
    int deaths;
    int assists;
    int damage;
} PlayerStats;

#define MAX_NEUTRALS 8
#define MAX_BUFFS 16
#define BUFF_DURATION 120 // ticks (6 seconds at 20 ticks/sec)

typedef struct {
    int id;
    float x, y;
    int hp;
    int alive;
} NeutralCreep;

typedef struct {
    int player_id;
    int type;
    int duration; // ticks left
} Buff;

// Update GameStatePacket
typedef struct {
    int tick;
    PlayerState players[MAX_PLAYERS];
    TurretState turrets[MAX_TURRETS];
    MinionState minions[MAX_MINIONS];
    int team_scores[2];
    int win_state;
    Obstacle obstacles[MAX_OBSTACLES];
    PlayerStats leaderboard[MAX_LEADERBOARD];
    NeutralCreep neutrals[MAX_NEUTRALS];
    Buff buffs[MAX_BUFFS];
    unsigned char vision[2][MAP_HEIGHT][MAP_WIDTH];
    int lobby_state; // 0 = waiting, 1 = ban, 2 = pick, 3 = ready, 4 = in-game
    int team_selection[MAX_PLAYERS];
    int banned_heroes[MAX_BANNED_HEROES]; // Indices of banned heroes
} GameStatePacket;

// New packet for hero selection and banning
typedef struct {
    int player_id;
    int hero_id;
} HeroSelectPacket;

typedef struct {
    int player_id;
    int hero_id;
} HeroPickPacket;

typedef struct {
    int player_id;
    int hero_id;
} HeroBanPacket;


// Extend PlayerCommand for abilities
// cmd_type: 1 = move, 2 = ability
// For ability: ability_type, target_id, extra params

typedef struct {
    int player_id;
    int cmd_type;
    float dx, dy;
    int tick; // client tick when command was issued
    int timestamp; // client-side timestamp (ms)
    int seq; // sequence number for anti-cheat/rate limiting
    int reserved; // reserved for future anti-cheat data
} PlayerCommand;

typedef struct {
    int player_id;
    int item_type;
} ShopPacket;

typedef struct {
    int player_id;
    int is_spectator;
} SpectatePacket;

typedef struct {
    int player_id;
    int ready;
} LobbyPacket;

typedef struct {
    int player_id;
    int team;
} TeamSelectPacket;


typedef struct {
    int player_id;
    int ability_slot;
} AbilityUpgradePacket;

#define PKT_STATE_DELTA 13

// Ranked matchmaking system

#define PKT_RANKED_LEAVE_QUEUE 15



// Rank divisions (1-4, with 1 being highest)
#define RANK_DIVISIONS 4

typedef struct {
    int player_id;
    RankTier tier;
    int division;      // 1-4, with 1 being highest
    int lp;           // League Points (0-100)
    int elo;          // Hidden ELO rating
    int wins;
    int losses;
    int placement_matches_remaining;
    int season;       // Current season number
    int peak_tier;    // Highest tier achieved this season
    int peak_division;
} RankedStats;

typedef struct {
    int player_id;
    QueueType queue_type;  // Type of queue (SOLO_DUO, FLEX, PLACEMENT)
    int queue_time;   // How long player has been in queue (ticks)
    int estimated_wait; // Estimated wait time
} RankedQueuePacket;

typedef struct {
    int player_id;
    int match_id;
    int accept_timeout; // Time to accept match (ticks)
} RankedMatchFoundPacket;

typedef struct {
    int player_id;
    int match_id;
    int accepted;     // 1 = accepted, 0 = declined
} RankedMatchResponsePacket;

typedef struct {
    int player_id;
    int old_elo;
    int new_elo;
    int elo_change;
    RankTier old_tier;
    int old_division;
    RankTier new_tier;
    int new_division;
    int lp_change;
    int placement_matches_remaining;
} RankedResultPacket;

// Season information
#define MAX_SEASONS 10
#define PLACEMENT_MATCHES 10
#define ELO_K_FACTOR 32
#define ELO_K_FACTOR_PLACEMENT 40

typedef struct {
    int season_number;
    char season_name[32];
    int start_date;   // Unix timestamp
    int end_date;     // Unix timestamp
    int is_active;
} SeasonInfo;


// Matchmaking criteria
typedef struct {
    int player_id;
    QueueType queue_type;
    RankTier tier;
    int division;
    int elo;
    int estimated_wait;
    int max_wait_time;
} MatchmakingCriteria;

// Delta for a single player
typedef struct {
    int id;
    int changed_fields; // Bitmask: 1=pos, 2=hp, 4=gold, 8=damage, 16=level, etc.
    float x, y;
    int hp;
    int gold;
    int damage;
    int level;
    // Add more fields as needed
} DeltaPlayerState;

// Delta for a single minion
typedef struct {
    int id;
    int changed_fields; // Bitmask: 1=pos, 2=hp, 4=alive, etc.
    float x, y;
    int hp;
    int alive;
    // Add more fields as needed
} DeltaMinionState;

// Delta for a single turret
typedef struct {
    int id;
    int changed_fields; // Bitmask: 1=pos, 2=hp, 4=alive, etc.
    float x, y;
    int hp;
    int alive;
    // Add more fields as needed
} DeltaTurretState;

// Delta for the whole game state (extended)
typedef struct {
    int tick;
    int num_players;
    DeltaPlayerState players[MAX_PLAYERS];
    int num_minions;
    DeltaMinionState minions[MAX_MINIONS];
    int num_turrets;
    DeltaTurretState turrets[MAX_TURRETS];
    // Add more for obstacles, neutrals, etc. as needed
} DeltaGameStatePacket;

typedef struct {
    int player_id;
    int skin_id;
    int cosmetic_id;
} SkinSelectPacket;

// Serialization functions
size_t serialize_gamestate(const GameStatePacket* state, unsigned char* buffer, size_t buffer_size);
size_t deserialize_gamestate(GameStatePacket* state, const unsigned char* buffer, size_t buffer_size);
size_t serialize_playercommand(const PlayerCommand* cmd, unsigned char* buffer, size_t buffer_size);
size_t deserialize_playercommand(PlayerCommand* cmd, const unsigned char* buffer, size_t buffer_size);

// Robust serialization functions (cross-platform, field-by-field, handles endianness)
size_t pack_gamestate(const GameStatePacket* state, unsigned char* buffer, size_t buffer_size);
size_t unpack_gamestate(GameStatePacket* state, const unsigned char* buffer, size_t buffer_size);
size_t pack_playercommand(const PlayerCommand* cmd, unsigned char* buffer, size_t buffer_size);
size_t unpack_playercommand(PlayerCommand* cmd, const unsigned char* buffer, size_t buffer_size);
size_t pack_heroselect(const HeroSelectPacket* pkt, unsigned char* buffer, size_t buffer_size);
size_t unpack_heroselect(HeroSelectPacket* pkt, const unsigned char* buffer, size_t buffer_size);
size_t pack_heroban(const HeroBanPacket* pkt, unsigned char* buffer, size_t buffer_size);
size_t unpack_heroban(HeroBanPacket* pkt, const unsigned char* buffer, size_t buffer_size);
size_t pack_abilityupgrade(const AbilityUpgradePacket* pkt, unsigned char* buffer, size_t buffer_size);
size_t unpack_abilityupgrade(AbilityUpgradePacket* pkt, const unsigned char* buffer, size_t buffer_size);
size_t pack_gamestate_delta(const DeltaGameStatePacket* delta, unsigned char* buffer, size_t buffer_size);
size_t unpack_gamestate_delta(DeltaGameStatePacket* delta, const unsigned char* buffer, size_t buffer_size);
size_t pack_skinselect(const SkinSelectPacket* pkt, unsigned char* buffer, size_t buffer_size);
size_t unpack_skinselect(SkinSelectPacket* pkt, const unsigned char* buffer, size_t buffer_size);

// Buffer for storing game state history for replay
typedef struct {
    GameStatePacket states[REPLAY_MAX_TICKS];
    int head; // Next write position
    int size; // Number of valid states
} ReplayBuffer;

// Control structure for replay playback
typedef struct {
    int is_playing;
    int current_tick;
    int speed; // 1=normal, 2=fast, -1=reverse, etc.
} ReplayControl;

#define BOT_TEAM 99 // Use a special team value for bots

// Event/Quest/Achievement types
#define EVENT_TYPE_KILLSTREAK 1
#define EVENT_TYPE_OBJECTIVE 2
#define QUEST_TYPE_WIN_GAME 1
#define QUEST_TYPE_KILL_ENEMIES 2
#define ACHIEVEMENT_TYPE_FIRST_BLOOD 1
#define ACHIEVEMENT_TYPE_WIN_10_GAMES 2



// Per-player quest/achievement progress


#define PKT_SKIN_SELECT 14



// Persistent player stats
typedef struct {
    char username[MAX_USERNAME_LEN];
    int player_id;
    int total_games;
    int total_wins;
    int total_kills;
    int total_deaths;
    int total_assists;
    int total_gold;
    int total_exp;
    int highest_level;
    // Add more as needed
} PersistentPlayerStats;

// Match result
typedef struct {
    int match_id;
    int player_id;
    int team;
    int win;
    int kills;
    int deaths;
    int assists;
    int gold;
    int exp;
    int level;
    // Add more as needed
} MatchResult;

// Leaderboard entry
typedef struct {
    char username[MAX_USERNAME_LEN];
    int player_id;
    int score;
    int total_wins;
    int total_kills;
    // Add more as needed
} LeaderboardEntry;

#define PKT_SPECTATOR_JOIN 20
#define PKT_SPECTATOR_LEAVE 21
#define PKT_REPLAY_CONTROL 22
#define PKT_REPLAY_DATA 23

typedef struct {
    int spectator_id;
    int follow_player_id; // -1 for free camera
    int team_restricted;  // 1 if can only see one team
} SpectatorJoinPacket;

typedef struct {
    int spectator_id;
} SpectatorLeavePacket;

typedef struct {
    int spectator_id;
    int command; // 0=play, 1=pause, 2=rewind, 3=ff, 4=goto
    int target_tick; // for goto/rewind/ff
} ReplayControlPacket;

typedef struct {
    int tick;
    int data_size;
    unsigned char data[2048]; // Serialized GameStatePacket or delta
} ReplayDataPacket;

// Lobby player state
typedef struct {
    int player_id;
    char username[MAX_USERNAME_LEN];
    int team;
    int ready;
    int is_spectator; // 1 if spectator, 0 if player
    int last_active_tick; // For timeout tracking
} LobbyPlayerState;
// =================== GAME SETTINGS STRUCT ===================
typedef struct {
    int map_id;
    int game_mode;
    int max_players;
    // Add more fields as needed for your game's settings
} GameSettings;

typedef struct {
    LobbyPlayerState players[MAX_LOBBY_PLAYERS];
    int num_players;
    int state; // 0=waiting, 1=ready, 2=starting, etc.
    char chat[MAX_LOBBY_CHAT][64];
    int chat_count;
    int host_player_id; // Player ID of the lobby host/leader
    GameSettings settings; // Custom game settings
} LobbyStatePacket;

#define PKT_LOBBY_JOIN 30
#define PKT_LOBBY_LEAVE 31
#define PKT_LOBBY_READY 32
#define PKT_LOBBY_TEAM_SELECT 33
#define PKT_LOBBY_CHAT 34
#define PKT_LOBBY_KICK 35
#define PKT_LOBBY_SETTINGS 36

typedef struct {
    int player_id;
    char username[MAX_USERNAME_LEN];
    int is_spectator;  // 1 if joining as spectator, 0 if joining as player
} LobbyJoinPacket;

typedef struct {
    int player_id;
} LobbyLeavePacket;

typedef struct {
    int player_id;
    int ready;
} LobbyReadyPacket;

typedef struct {
    int player_id;
    int team;
} LobbyTeamSelectPacket;

typedef struct {
    int player_id;
    char message[64];
} LobbyChatPacket;

// Movement packet for player movement commands
typedef struct {
    float dx;  // Delta X movement
    float dy;  // Delta Y movement
} MovePacket;

// Ability packet for ability usage
typedef struct {
    int ability_slot;  // Which ability to use (0-3)
    float target_x;    // Target X coordinate (for targeted abilities)
    float target_y;    // Target Y coordinate (for targeted abilities)
    int target_id;     // Target player ID (for unit-targeted abilities)
} AbilityPacket;

typedef struct {
    int host_player_id;
    int target_player_id;
    char reason[64]; // Optional kick reason
} LobbyKickPacket;

typedef struct {
    int host_player_id;
    GameSettings settings;
} LobbySettingsPacket;

#define STEALTH_TYPE_NONE 0
#define STEALTH_TYPE_INVISIBLE 1
#define STEALTH_TYPE_CAMOUFLAGE 2
#define STEALTH_TYPE_SHADOW 3


#endif // PROTOCOL_H
