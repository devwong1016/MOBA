#include "graphics/font.h"
#include <GL/gl.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h> // For error printing
#include "graphics/texture.h"

BitmapFont* font_load(const char* image_path, int char_w, int char_h) {
    if (!image_path || char_w <= 0 || char_h <= 0) {
        fprintf(stderr, "[font_load] Invalid arguments: path=%s, char_w=%d, char_h=%d\n", image_path ? image_path : "(null)", char_w, char_h);
        return NULL;
    }
    BitmapFont* font = malloc(sizeof(BitmapFont));
    if (!font) {
        fprintf(stderr, "[font_load] Failed to allocate BitmapFont struct.\n");
        return NULL;
    }
    Texture* tex = texture_load(image_path);
    if (!tex) {
        fprintf(stderr, "[font_load] Failed to load font texture: %s\n", image_path);
        free(font);
        return NULL;
    }
    font->tex_id = tex->id;
    font->char_w = char_w;
    font->char_h = char_h;
    // Optionally free tex if not needed elsewhere
    free(tex);
    return font;
}

 