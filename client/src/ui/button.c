#include "ui/button.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>

static void button_draw(UIElement* elem) {
    UIButton* btn = (UIButton*)elem->data;
    renderer2d_draw_texture(elem->x, elem->y, elem->width, elem->height,
        btn->is_pressed ? btn->pressed : btn->normal, 1.0f);
}

static int button_handle_input(UIElement* elem, float mx, float my, int down) {
    UIButton* btn = (UIButton*)elem->data;
    int inside = (mx >= elem->x && mx <= elem->x + elem->width &&
                  my >= elem->y && my <= elem->y + elem->height);
    if (inside && down && !btn->is_pressed) {
        btn->is_pressed = 1;
        if (btn->on_click) btn->on_click();
        return 1;
    } else if (!down) {
        btn->is_pressed = 0;
    }
    return 0;
}

UIElement* ui_button_create(float x, float y, float w, float h, Texture* normal, Texture* pressed, void (*on_click)()) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIButton* btn = malloc(sizeof(UIButton));
    btn->normal = normal;
    btn->pressed = pressed;
    btn->is_pressed = 0;
    btn->on_click = on_click;
    elem->type = UI_BUTTON;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = button_draw;
    elem->handle_input = button_handle_input;
    elem->data = btn;
    elem->next = NULL;
    return elem;
} 