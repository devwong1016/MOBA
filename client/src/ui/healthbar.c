#include "ui/healthbar.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>

static void healthbar_draw(UIElement* elem) {
    UIHealthBar* bar = (UIHealthBar*)elem->data;
    renderer2d_draw_quad(elem->x, elem->y, elem->width, elem->height, 0.2f, 0.2f, 0.2f, 1.0f);
    float w = elem->width * bar->value;
    renderer2d_draw_quad(elem->x, elem->y, w, elem->height, bar->r, bar->g, bar->b, 1.0f);
}

UIElement* ui_healthbar_create(float x, float y, float w, float h, float value, float r, float g, float b) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIHealthBar* bar = malloc(sizeof(UIHealthBar));
    bar->value = value;
    bar->max_value = 1.0f;
    bar->r = r; bar->g = g; bar->b = b;
    elem->type = UI_HEALTHBAR;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = healthbar_draw;
    elem->handle_input = NULL;
    elem->data = bar;
    elem->next = NULL;
    return elem;
}

void ui_healthbar_set_value(UIElement* elem, float value) {
    if (!elem || elem->type != UI_HEALTHBAR) return;
    UIHealthBar* bar = (UIHealthBar*)elem->data;
    bar->value = value;
} 