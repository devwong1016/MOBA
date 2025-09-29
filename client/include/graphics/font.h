#pragma once

typedef struct { unsigned int tex_id; int char_w, char_h; } BitmapFont;

#ifdef __cplusplus
extern "C" {
#endif

BitmapFont* font_load(const char* image_path, int char_w, int char_h);
void renderer2d_draw_text(const char* text, float x, float y, BitmapFont* font, float r, float g, float b, float a);

#ifdef __cplusplus
}
#endif 