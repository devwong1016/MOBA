#ifndef ASSETS_H
#define ASSETS_H

#include "graphics/texture.h"
#include "graphics/font.h"

#ifdef __cplusplus
extern "C" {
#endif

void assets_init();
void assets_shutdown();
Texture* get_texture(const char* name);
BitmapFont* get_font(const char* name);
// Add sound API as needed

#ifdef __cplusplus
}
#endif

#endif // ASSETS_H 