#ifndef INPUT_H
#define INPUT_H

#include <stdbool.h>
#include <GLFW/glfw3.h>

#ifdef __cplusplus
extern "C" {
#endif

void input_init(GLFWwindow* window);
void input_update();
bool input_key_down(int key);
bool input_key_pressed(int key);
bool input_key_released(int key);
void input_get_mouse_pos(double* x, double* y);
bool input_mouse_down(int button);
bool input_mouse_pressed(int button);
bool input_mouse_released(int button);
// Add joystick API as needed

#ifdef __cplusplus
}
#endif

#endif // INPUT_H 