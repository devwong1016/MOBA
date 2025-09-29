#include "ui/chatbox.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#include <string.h>

static void chatbox_draw(UIElement* elem) {
    UIChatBox* chat = (UIChatBox*)elem->data;
    renderer2d_draw_quad(elem->x, elem->y, elem->width, elem->height, 0,0,0,0.5f);
    for (int i = 0; i < chat->message_count; ++i) {
        renderer2d_draw_text(chat->messages[i], elem->x + 5, elem->y + 5 + i * 18, chat->font, 1,1,1,1);
    }
}

UIElement* ui_chatbox_create(float x, float y, float w, float h, BitmapFont* font) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIChatBox* chat = malloc(sizeof(UIChatBox));
    memset(chat->messages, 0, sizeof(chat->messages));
    chat->message_count = 0;
    chat->font = font;
    elem->type = UI_CUSTOM;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = chatbox_draw;
    elem->handle_input = NULL;
    elem->data = chat;
    elem->next = NULL;
    return elem;
}

void ui_chatbox_add_message(UIElement* elem, const char* msg) {
    UIChatBox* chat = (UIChatBox*)elem->data;
    if (chat->message_count < 5) {
        strncpy(chat->messages[chat->message_count++], msg, 63);
    } else {
        for (int i = 1; i < 5; ++i)
            strcpy(chat->messages[i-1], chat->messages[i]);
        strncpy(chat->messages[4], msg, 63);
    }
} 