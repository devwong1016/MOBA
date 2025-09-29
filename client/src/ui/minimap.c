#include "ui/minimap.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#include <stdio.h> // Added for debug output

static void minimap_draw(UIElement* elem) {
    UIMinimap* map = (UIMinimap*)elem->data;
    renderer2d_draw_texture(elem->x, elem->y, elem->width, elem->height, map->map_bg, 1.0f);
}

UIElement* ui_minimap_create(float x, float y, float w, float h, Texture* map_bg) {
    UIElement* elem = malloc(sizeof(UIElement));
    UIMinimap* map = malloc(sizeof(UIMinimap));
    map->map_bg = map_bg;
    elem->type = UI_MINIMAP;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = minimap_draw;
    elem->handle_input = NULL;
    elem->data = map;
    elem->next = NULL;
    return elem;
} 