#pragma once
#include "ui/ui_element.h"
#include "graphics/texture.h"

typedef struct {
    Texture* map_bg;
} UIMinimap;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_minimap_create(float x, float y, float w, float h, Texture* map_bg);

#ifdef __cplusplus
}
#endif 