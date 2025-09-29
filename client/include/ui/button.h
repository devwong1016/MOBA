#pragma once
#include "ui/ui_element.h"
#include "graphics/texture.h"

typedef struct {
    Texture* normal;
    Texture* pressed;
    int is_pressed;
    void (*on_click)();
} UIButton;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_button_create(float x, float y, float w, float h, Texture* normal, Texture* pressed, void (*on_click)());

#ifdef __cplusplus
}
#endif 