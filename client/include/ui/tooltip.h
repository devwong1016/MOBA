#pragma once
#include "ui/ui_element.h"
#include "graphics/font.h"

typedef struct {
    char text[128];
    BitmapFont* font;
    float timer;
    float duration;
} UITooltip;

typedef struct {
    double mx, my;
    BitmapFont* font;
} TooltipContext;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_tooltip_create(float x, float y, float w, float h, const char* text, BitmapFont* font, float duration);
void ui_tooltip_show(UIElement* elem, const char* text, float duration);
void renderer2d_draw_tooltip(const char* text, float x, float y, BitmapFont* font);

#ifdef __cplusplus
}
#endif 