#include "items.h"
#include "g_protocol.h"
#include "player.h"

void apply_item_effects(int player_id) {
    for (int i = 0; i < MAX_ITEMS; ++i) {
        if (players[player_id].items[i].type == ITEM_TYPE_HP) {
            players[player_id].hp += 20;
        } else if (players[player_id].items[i].type == ITEM_TYPE_DMG) {
            // Could increase ability/minion/turret damage
        }
    }
} 