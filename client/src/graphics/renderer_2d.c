#include "graphics/renderer_2d.h"
#include <GL/gl.h>
#include <math.h>

static int g_width, g_height;

void renderer2d_init(int screen_width, int screen_height) {
    g_width = screen_width; g_height = screen_height;
    glViewport(0, 0, screen_width, screen_height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, screen_width, screen_height, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void renderer2d_begin() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
}

void renderer2d_end() {
    // No-op for now
}

void renderer2d_draw_quad(float x, float y, float w, float h, float r, float g, float b, float a) {
    glColor4f(r, g, b, a);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
    glColor4f(1, 1, 1, 1);
}

void renderer2d_draw_texture(float x, float y, float w, float h, Texture* tex, float alpha) {
    if (!tex) return;
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, tex->id);
    glColor4f(1, 1, 1, alpha);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex2f(x, y);
    glTexCoord2f(1, 0); glVertex2f(x + w, y);
    glTexCoord2f(1, 1); glVertex2f(x + w, y + h);
    glTexCoord2f(0, 1); glVertex2f(x, y + h);
    glEnd();
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glColor4f(1, 1, 1, 1);
}

void renderer2d_draw_text(const char* text, float x, float y, BitmapFont* font, float r, float g, float b, float a) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, font->tex_id);
    glColor4f(r, g, b, a);
    float cx = x;
    for (const char* p = text; *p; ++p) {
        int ch = *p - 32; // ASCII offset
        float tx = (ch % 16) / 16.0f, ty = (ch / 16) / 6.0f;
        glBegin(GL_QUADS);
        glTexCoord2f(tx, ty); glVertex2f(cx, y);
        glTexCoord2f(tx+1.0f/16, ty); glVertex2f(cx+font->char_w, y);
        glTexCoord2f(tx+1.0f/16, ty+1.0f/6); glVertex2f(cx+font->char_w, y+font->char_h);
        glTexCoord2f(tx, ty+1.0f/6); glVertex2f(cx, y+font->char_h);
        glEnd();
        cx += font->char_w;
    }
    glBindTexture(GL_TEXTURE_2D, 0);
    glDisable(GL_TEXTURE_2D);
    glColor4f(1,1,1,1);
}

void renderer2d_draw_radial_cooldown(float cx, float cy, float radius, float percent, float r, float g, float b, float a) {
    int segments = 32;
    float angle = percent * 2.0f * 3.1415926f;
    glColor4f(r, g, b, a);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= segments * percent; ++i) {
        float theta = i * 2.0f * 3.1415926f / segments;
        glVertex2f(cx + cosf(theta) * radius, cy + sinf(theta) * radius);
    }
    glEnd();
    glColor4f(1,1,1,1);
}

void renderer2d_shutdown() {} 