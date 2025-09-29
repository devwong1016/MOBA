#pragma once
#include "ui/ui_element.h"
#include "graphics/font.h"

typedef struct {
    char message[64];
    float timer;
    BitmapFont* font;
} UINotification;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_notification_create(float x, float y, float w, float h, BitmapFont* font);
void ui_notification_show(UIElement* elem, const char* msg, float duration);

#ifdef __cplusplus
}
#endif 