#include "ui/timer.h"
void ui_timer_start(UITimer* t, float duration) { t->time = 0; t->duration = duration; t->active = 1; }
void ui_timer_update(UITimer* t, float dt) { if (t->active) t->time += dt; }
int ui_timer_done(UITimer* t) { return t->active && t->time >= t->duration; } 