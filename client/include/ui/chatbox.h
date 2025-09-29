#pragma once
#include "ui/ui_element.h"
#include "graphics/font.h"

typedef struct {
    char messages[5][64];
    int message_count;
    BitmapFont* font;
} UIChatBox;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_chatbox_create(float x, float y, float w, float h, BitmapFont* font);
void ui_chatbox_add_message(UIElement* elem, const char* msg);

#ifdef __cplusplus
}
#endif 