#pragma once

typedef enum {
    UI_STATE_MENU,
    UI_STATE_INGAME,
    UI_STATE_PAUSE
} UIState;

typedef enum {
    UI_BUTTON,
    UI_JOYSTICK,
    UI_HEALTHBAR,
    UI_SKILLBAR,
    UI_MINIMAP,
    UI_CUSTOM
} UIElementType;

typedef enum { ANCHOR_TOPLEFT, ANCHOR_TOPRIGHT, ANCHOR_BOTTOMLEFT, ANCHOR_BOTTOMRIGHT, ANCHOR_CENTER } UIAnchor;

struct UIElement;
typedef struct UIElement {
    UIElementType type;
    float x, y, width, height;
    int visible;
    void (*draw)(struct UIElement*);
    int (*handle_input)(struct UIElement*, float mx, float my, int down);
    void (*update)(struct UIElement*, float dt);
    void* data;
    struct UIElement* next;
    UIAnchor anchor;
    UIState state;
    const char* tooltip;
} UIElement; 