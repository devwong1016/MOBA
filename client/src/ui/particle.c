#include "ui/particle.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>
#define MAX_UI_PARTICLES 128

static UIParticle particles[MAX_UI_PARTICLES];

void ui_particle_spawn(float x, float y, float r, float g, float b, float a) {
    for (int i = 0; i < MAX_UI_PARTICLES; ++i) {
        if (particles[i].life <= 0) {
            particles[i].x = x;
            particles[i].y = y;
            particles[i].vx = ((rand() % 100) / 50.0f - 1.0f) * 2.0f;
            particles[i].vy = ((rand() % 100) / 50.0f - 1.0f) * 2.0f;
            particles[i].life = 1.0f;
            particles[i].r = r; particles[i].g = g; particles[i].b = b; particles[i].a = a;
            break;
        }
    }
}

void ui_particle_update(float dt) {
    for (int i = 0; i < MAX_UI_PARTICLES; ++i) {
        if (particles[i].life > 0) {
            particles[i].x += particles[i].vx * dt * 60.0f;
            particles[i].y += particles[i].vy * dt * 60.0f;
            particles[i].life -= dt;
        }
    }
}

void ui_particle_draw() {
    for (int i = 0; i < MAX_UI_PARTICLES; ++i) {
        if (particles[i].life > 0) {
            renderer2d_draw_quad(particles[i].x, particles[i].y, 6, 6, particles[i].r, particles[i].g, particles[i].b, particles[i].a * particles[i].life);
        }
    }
} 