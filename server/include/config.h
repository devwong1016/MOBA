#ifndef CONFIG_H
#define CONFIG_H

typedef struct {
    int tick_rate;
    int respawn_delay;
    int max_players;
    int port;
} ServerConfig;

extern ServerConfig config;
void load_config(const char* filename);

#endif // CONFIG_H 