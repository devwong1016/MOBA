#include "ui_manager.h"
#include <stdlib.h>
#include <stdio.h> // Added for debug output

static UIElement* head = NULL;
static UIState current_state = UI_STATE_MENU;
static UIElement* dragging_elem = NULL;
static float drag_offset_x, drag_offset_y;

void ui_manager_set_state(UIState state) { current_state = state; }

void ui_manager_init() { head = NULL; }

void ui_manager_add(UIElement* elem) {
    elem->next = head;
    head = elem;
    printf("[ui_manager_add] Added element at %f,%f with size %f,%f\n", elem->x, elem->y, elem->width, elem->height);
}

void ui_manager_draw() {
    
    for (UIElement* e = head; e; e = e->next) {
        if (!e->draw) {
            printf("Warning: UIElement type=%d has NULL draw pointer!\n", e->type);
        }
        
        if (e->visible && e->draw && (e->state == current_state)) e->draw(e);
    }
}

int ui_manager_handle_input(float mx, float my, int down) {
    if (down && !dragging_elem) {
        for (UIElement* e = head; e; e = e->next) {
            if (e->visible && e->handle_input && (e->state == current_state) && e->handle_input(e, mx, my, down)) {
                dragging_elem = e;
                drag_offset_x = mx - e->x;
                drag_offset_y = my - e->y;
                break;
            }
        }
    }
    if (dragging_elem && down) {
        dragging_elem->x = mx - drag_offset_x;
        dragging_elem->y = my - drag_offset_y;
    }
    if (!down) {
        dragging_elem = NULL;
    }
    return dragging_elem != NULL;
}

void ui_manager_clear() {
    UIElement* e = head;
    while (e) {
        UIElement* next = e->next;
        free(e->data);
        free(e);
        e = next;
    }
    head = NULL;
}

void ui_manager_foreach(void (*fn)(UIElement*, void*), void* userdata) {
    for (UIElement* e = head; e; e = e->next) fn(e, userdata);
} 