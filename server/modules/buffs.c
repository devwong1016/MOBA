#include "buffs.h"
#include "../include/player.h"
#include <string.h>
#include "g_protocol.h"

Buff buffs[MAX_BUFFS];

void grant_buff(int player_id, int type) {
    for (int i = 0; i < MAX_BUFFS; ++i) {
        if (buffs[i].duration <= 0) {
            buffs[i].player_id = player_id;
            buffs[i].type = type;
            buffs[i].duration = BUFF_DURATION;
            break;
        }
    }
}

int has_buff(int player_id, int type) {
    for (int i = 0; i < MAX_BUFFS; ++i) {
        if (buffs[i].player_id == player_id && buffs[i].type == type && buffs[i].duration > 0) return 1;
    }
    return 0;
}

void update_buffs() {
    for (int i = 0; i < MAX_BUFFS; ++i) {
        if (buffs[i].duration > 0) buffs[i].duration--;
    }
}

void init_buffs() {
    memset(buffs, 0, sizeof(buffs));
} 