#pragma once
#include "ui_element.h"

#ifdef __cplusplus
extern "C" {
#endif

void ui_manager_set_state(UIState state);
void ui_manager_init();
void ui_manager_add(UIElement* elem);
void ui_manager_draw();
int ui_manager_handle_input(float mx, float my, int down);
void ui_manager_clear();
void ui_manager_foreach(void (*fn)(UIElement*, void*), void* userdata);

#ifdef __cplusplus
}
#endif 