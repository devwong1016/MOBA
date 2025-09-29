#include "ui/joystick.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#include <math.h>

static void joystick_draw(UIElement* elem) {
    UIJoystick* joy = (UIJoystick*)elem->data;
    float cx = elem->x + elem->width / 2;
    float cy = elem->y + elem->height / 2;
    float r = elem->width / 2;
    renderer2d_draw_texture(elem->x, elem->y, elem->width, elem->height, joy->base, 0.7f);
    float knob_x = cx + joy->value_x * r * 0.6f - joy->knob->width / 2;
    float knob_y = cy + joy->value_y * r * 0.6f - joy->knob->height / 2;
    renderer2d_draw_texture(knob_x, knob_y, joy->knob->width, joy->knob->height, joy->knob, 1.0f);
}

static int joystick_handle_input(UIElement* elem, float mx, float my, int down) {
    UIJoystick* joy = (UIJoystick*)elem->data;
    float cx = elem->x + elem->width / 2;
    float cy = elem->y + elem->height / 2;
    float r = elem->width / 2;
    float dx = mx - cx, dy = my - cy;
    float dist = sqrtf(dx*dx + dy*dy);
    if (down && dist < r) {
        joy->is_active = 1;
        if (dist > r * 0.6f) {
            dx *= (r * 0.6f) / dist;
            dy *= (r * 0.6f) / dist;
        }
        joy->value_x = dx / (r * 0.6f);
        joy->value_y = dy / (r * 0.6f);
        return 1;
    } else if (!down) {
        joy->is_active = 0;
        joy->value_x = 0;
        joy->value_y = 0;
    }
    return 0;
}

UIElement* ui_joystick_create(float x, float y, float radius, Texture* base, Texture* knob) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIJoystick* joy = malloc(sizeof(UIJoystick));
    joy->base = base;
    joy->knob = knob;
    joy->value_x = 0;
    joy->value_y = 0;
    joy->is_active = 0;
    elem->type = UI_JOYSTICK;
    elem->x = x; elem->y = y; elem->width = radius*2; elem->height = radius*2;
    elem->visible = 1;
    elem->draw = joystick_draw;
    elem->handle_input = joystick_handle_input;
    elem->data = joy;
    elem->next = NULL;
    return elem;
} 