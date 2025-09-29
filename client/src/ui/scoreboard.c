#include "ui/scoreboard.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#include <stdio.h>

static void scoreboard_draw(UIElement* elem) {
    UIScoreboard* board = (UIScoreboard*)elem->data;
    char buf[128];
    snprintf(buf, sizeof(buf), "T1: %d  T2: %d  K/D/A: %d/%d/%d",
             board->team1_score, board->team2_score, board->kills, board->deaths, board->assists);
    renderer2d_draw_quad(elem->x, elem->y, elem->width, elem->height, 0,0,0,0.7f);
    renderer2d_draw_text(buf, elem->x + 10, elem->y + 10, board->font, 1,1,1,1);
}

UIElement* ui_scoreboard_create(float x, float y, float w, float h, BitmapFont* font) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIScoreboard* board = malloc(sizeof(UIScoreboard));
    board->team1_score = 0; board->team2_score = 0;
    board->kills = 0; board->deaths = 0; board->assists = 0;
    board->font = font;
    elem->type = UI_CUSTOM;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = scoreboard_draw;
    elem->handle_input = NULL;
    elem->data = board;
    elem->next = NULL;
    return elem;
}

void ui_scoreboard_set(UIScoreboard* board, int t1, int t2, int k, int d, int a) {
    board->team1_score = t1;
    board->team2_score = t2;
    board->kills = k;
    board->deaths = d;
    board->assists = a;
} 