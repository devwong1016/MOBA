#include "ui/tooltip.h"
#include "graphics/renderer_2d.h"
#include <string.h>
#include <stdlib.h>

void renderer2d_draw_tooltip(const char* text, float x, float y, BitmapFont* font) {
    float w = strlen(text) * font->char_w + 10;
    float h = font->char_h + 10;
    renderer2d_draw_quad(x, y, w, h, 0,0,0,0.8f);
    renderer2d_draw_text(text, x+5, y+5, font, 1,1,1,1);
}

static void tooltip_draw(UIElement* elem) {
    UITooltip* tip = (UITooltip*)elem->data;
    if (tip->timer > 0) {
        renderer2d_draw_tooltip(tip->text, elem->x, elem->y, tip->font);
    }
}

static void tooltip_update(UIElement* elem, float dt) {
    UITooltip* tip = (UITooltip*)elem->data;
    if (tip->timer > 0) tip->timer -= dt;
}

UIElement* ui_tooltip_create(float x, float y, float w, float h, const char* text, BitmapFont* font, float duration) {
    UIElement* elem = malloc(sizeof(UIElement));
    UITooltip* tip = malloc(sizeof(UITooltip));
    strncpy(tip->text, text, 127);
    tip->text[127] = 0;
    tip->font = font;
    tip->timer = duration;
    tip->duration = duration;
    elem->type = UI_CUSTOM;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = tooltip_draw;
    elem->update = tooltip_update;
    elem->handle_input = NULL;
    elem->data = tip;
    elem->next = NULL;
    return elem;
}

void ui_tooltip_show(UIElement* elem, const char* text, float duration) {
    UITooltip* tip = (UITooltip*)elem->data;
    strncpy(tip->text, text, 127);
    tip->text[127] = 0;
    tip->timer = duration;
    tip->duration = duration;
} 