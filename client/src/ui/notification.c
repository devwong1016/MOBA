#include "ui/notification.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#include <string.h>

static void notification_draw(UIElement* elem) {
    UINotification* note = (UINotification*)elem->data;
    if (note->timer > 0) {
        renderer2d_draw_quad(elem->x, elem->y, elem->width, elem->height, 0.2f,0.2f,0.2f,0.8f);
        renderer2d_draw_text(note->message, elem->x+10, elem->y+10, note->font, 1,1,0,1);
    }
}

static void notification_update(UIElement* elem, float dt) {
    UINotification* note = (UINotification*)elem->data;
    if (note->timer > 0) note->timer -= dt;
}

UIElement* ui_notification_create(float x, float y, float w, float h, BitmapFont* font) {
    UIElement* elem = malloc(sizeof(UIElement));
    UINotification* note = malloc(sizeof(UINotification));
    note->message[0] = 0;
    note->timer = 0;
    note->font = font;
    elem->type = UI_CUSTOM;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = notification_draw;
    elem->handle_input = NULL;
    elem->data = note;
    elem->next = NULL;
    elem->update = notification_update;
    return elem;
}

void ui_notification_show(UIElement* elem, const char* msg, float duration) {
    UINotification* note = (UINotification*)elem->data;
    strncpy(note->message, msg, 63);
    note->timer = duration;
} 