#pragma once
#include "ui/ui_element.h"

typedef struct {
    float value;
    float max_value;
    float r, g, b;
} UIHealthBar;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_healthbar_create(float x, float y, float w, float h, float value, float r, float g, float b);
void ui_healthbar_set_value(UIElement* elem, float value);

#ifdef __cplusplus
}
#endif 