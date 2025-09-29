#pragma once

typedef struct { float x, y, vx, vy, life, r, g, b, a; } UIParticle;

#ifdef __cplusplus
extern "C" {
#endif

void ui_particle_spawn(float x, float y, float r, float g, float b, float a);
void ui_particle_update(float dt);
void ui_particle_draw();

#ifdef __cplusplus
}
#endif 