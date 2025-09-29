#include "core/assets.h"
#include <string.h>
#include <stdlib.h>
#define MAX_ASSETS 128

static Texture* textures[MAX_ASSETS];
static char texture_names[MAX_ASSETS][64];
static int num_textures = 0;

static BitmapFont* fonts[MAX_ASSETS];
static char font_names[MAX_ASSETS][64];
static int num_fonts = 0;

void assets_init() {
    num_textures = 0;
    num_fonts = 0;
}

void assets_shutdown() {
    // TODO: Free all loaded textures and fonts
}

Texture* get_texture(const char* name) {
    for (int i = 0; i < num_textures; ++i) {
        if (strcmp(texture_names[i], name) == 0) return textures[i];
    }
    if (num_textures < MAX_ASSETS) {
        Texture* tex = texture_load(name);
        if (tex) {
            textures[num_textures] = tex;
            strncpy(texture_names[num_textures], name, 63);
            ++num_textures;
            return tex;
        }
    }
    return NULL;
}

BitmapFont* get_font(const char* name) {
    for (int i = 0; i < num_fonts; ++i) {
        if (strcmp(font_names[i], name) == 0) return fonts[i];
    }
    if (num_fonts < MAX_ASSETS) {
        BitmapFont* font = font_load(name, 16, 16);
        if (font) {
            fonts[num_fonts] = font;
            strncpy(font_names[num_fonts], name, 63);
            ++num_fonts;
            return font;
        }
    }
    return NULL;
} 