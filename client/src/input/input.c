#include "input/input.h"
#include <GLFW/glfw3.h>
#include <string.h>

static GLFWwindow* g_window = NULL;
static char key_down[512] = {0};
static char key_pressed[512] = {0};
static char key_released[512] = {0};
static char mouse_down[8] = {0};
static char mouse_pressed[8] = {0};
static char mouse_released[8] = {0};

void input_init(GLFWwindow* window) {
    g_window = window;
    memset(key_down, 0, sizeof(key_down));
    memset(key_pressed, 0, sizeof(key_pressed));
    memset(key_released, 0, sizeof(key_released));
    memset(mouse_down, 0, sizeof(mouse_down));
    memset(mouse_pressed, 0, sizeof(mouse_pressed));
    memset(mouse_released, 0, sizeof(mouse_released));
}

void input_update() {
    for (int k = 0; k < 512; ++k) {
        int state = glfwGetKey(g_window, k);
        if (state == GLFW_PRESS) {
            if (!key_down[k]) key_pressed[k] = 1;
            key_down[k] = 1;
        } else {
            if (key_down[k]) key_released[k] = 1;
            key_down[k] = 0;
        }
    }
    for (int b = 0; b < 8; ++b) {
        int state = glfwGetMouseButton(g_window, b);
        if (state == GLFW_PRESS) {
            if (!mouse_down[b]) mouse_pressed[b] = 1;
            mouse_down[b] = 1;
        } else {
            if (mouse_down[b]) mouse_released[b] = 1;
            mouse_down[b] = 0;
        }
    }
}

bool input_key_down(int key) { return key_down[key]; }
bool input_key_pressed(int key) { bool v = key_pressed[key]; key_pressed[key] = 0; return v; }
bool input_key_released(int key) { bool v = key_released[key]; key_released[key] = 0; return v; }
void input_get_mouse_pos(double* x, double* y) { glfwGetCursorPos(g_window, x, y); }
bool input_mouse_down(int button) { return mouse_down[button]; }
bool input_mouse_pressed(int button) { bool v = mouse_pressed[button]; mouse_pressed[button] = 0; return v; }
bool input_mouse_released(int button) { bool v = mouse_released[button]; mouse_released[button] = 0; return v; } 