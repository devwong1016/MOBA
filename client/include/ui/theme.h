#pragma once
#include "graphics/texture.h"
typedef struct {
    Texture* button_normal;
    Texture* button_pressed;
    // ... more assets/colors as needed
} UITheme;

#ifdef __cplusplus
extern "C" {
#endif

extern UITheme g_theme;

#ifdef __cplusplus
}
#endif 