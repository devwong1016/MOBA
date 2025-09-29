#pragma once
#include "ui/ui_element.h"
#include "graphics/font.h"

typedef struct {
    int team1_score;
    int team2_score;
    int kills;
    int deaths;
    int assists;
    BitmapFont* font;
} UIScoreboard;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_scoreboard_create(float x, float y, float w, float h, BitmapFont* font);
void ui_scoreboard_set(UIScoreboard* board, int t1, int t2, int k, int d, int a);

#ifdef __cplusplus
}
#endif 