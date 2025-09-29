#pragma once
#include "ui/ui_element.h"
#include "graphics/texture.h"

typedef struct {
    Texture* base;
    Texture* knob;
    float value_x, value_y;
    int is_active;
} UIJoystick;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_joystick_create(float x, float y, float radius, Texture* base, Texture* knob);

#ifdef __cplusplus
}
#endif 