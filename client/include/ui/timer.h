#pragma once
typedef struct { float time; float duration; int active; } UITimer;

#ifdef __cplusplus
extern "C" {
#endif

void ui_timer_start(UITimer* t, float duration);
void ui_timer_update(UITimer* t, float dt);
int ui_timer_done(UITimer* t);

#ifdef __cplusplus
}
#endif 