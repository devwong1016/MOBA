#pragma once
#include "graphics/texture.h"
#include "graphics/font.h"

#ifdef __cplusplus
extern "C" {
#endif

void renderer2d_init(int screen_width, int screen_height);
void renderer2d_begin();
void renderer2d_end();
void renderer2d_draw_quad(float x, float y, float w, float h, float r, float g, float b, float a);
void renderer2d_draw_texture(float x, float y, float w, float h, Texture* tex, float alpha);
void renderer2d_draw_text(const char* text, float x, float y, BitmapFont* font, float r, float g, float b, float a);
void renderer2d_draw_radial_cooldown(float cx, float cy, float radius, float percent, float r, float g, float b, float a);
void renderer2d_shutdown();

#ifdef __cplusplus
}
#endif 