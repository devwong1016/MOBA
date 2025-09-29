#include "config.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

ServerConfig config = {20, 60, 16, 19901};

void load_config(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (!f) return;
    char line[128];
    while (fgets(line, sizeof(line), f)) {
        char key[32]; int val;
        if (sscanf(line, "%31[^=]=%d", key, &val) == 2) {
            for (char* p = key; *p; ++p) *p = tolower(*p);
            if (strcmp(key, "tick_rate") == 0) config.tick_rate = val;
            else if (strcmp(key, "respawn_delay") == 0) config.respawn_delay = val;
            else if (strcmp(key, "max_players") == 0) config.max_players = val;
            else if (strcmp(key, "port") == 0) config.port = val;
        }
    }
    fclose(f);
} 