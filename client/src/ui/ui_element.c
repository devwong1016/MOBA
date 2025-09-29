#include "ui/ui_element.h"

void ui_element_update_layout(UIElement* elem, int screen_w, int screen_h) {
    switch (elem->anchor) {
        case ANCHOR_TOPLEFT: elem->x = 10; elem->y = 10; break;
        case ANCHOR_TOPRIGHT: elem->x = screen_w - elem->width - 10; elem->y = 10; break;
        case ANCHOR_BOTTOMLEFT: elem->x = 10; elem->y = screen_h - elem->height - 10; break;
        case ANCHOR_BOTTOMRIGHT: elem->x = screen_w - elem->width - 10; elem->y = screen_h - elem->height - 10; break;
        case ANCHOR_CENTER: elem->x = (screen_w - elem->width) / 2; elem->y = (screen_h - elem->height) / 2; break;
    }
} 