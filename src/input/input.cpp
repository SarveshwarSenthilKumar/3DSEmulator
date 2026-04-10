#include "input/input.h"
#include <iostream>

Input* Input::instance = nullptr;

Input::Input() : window(nullptr), currentButtons(0), previousButtons(0) {
    touch.touching = false;
    touch.x = touch.y = 0.0f;
    circlePad.x = circlePad.y = 0.0f;
}

Input::~Input() {}

bool Input::initialize(GLFWwindow* window) {
    this->window = window;
    instance = this;
    
    // Set callbacks
    glfwSetKeyCallback(window, keyCallback);
    glfwSetMouseButtonCallback(window, mouseButtonCallback);
    glfwSetCursorPosCallback(window, cursorPositionCallback);
    
    return true;
}

void Input::update() {
    previousButtons = currentButtons;
    updateCirclePad();
}

bool Input::isPressed(uint32_t button) const {
    return (currentButtons & button) != 0;
}

bool Input::wasPressed(uint32_t button) const {
    return (previousButtons & button) != 0;
}

bool Input::justPressed(uint32_t button) const {
    return ((currentButtons & button) != 0) && ((previousButtons & button) == 0);
}

bool Input::justReleased(uint32_t button) const {
    return ((currentButtons & button) == 0) && ((previousButtons & button) != 0);
}

void Input::keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
    if (!instance) return;
    
    uint32_t button = instance->mapKeyToButton(key);
    if (button == 0) return;
    
    if (action == GLFW_PRESS) {
        instance->currentButtons |= button;
    } else if (action == GLFW_RELEASE) {
        instance->currentButtons &= ~button;
    }
}

void Input::mouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    if (!instance) return;
    
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        instance->touch.touching = (action == GLFW_PRESS);
    }
}

void Input::cursorPositionCallback(GLFWwindow* window, double xpos, double ypos) {
    if (!instance) return;
    
    // Map mouse position to touch screen coordinates
    instance->touch.x = static_cast<float>(xpos);
    instance->touch.y = static_cast<float>(ypos);
}

uint32_t Input::mapKeyToButton(int key) const {
    switch (key) {
        case GLFW_KEY_A: return BUTTON_A;
        case GLFW_KEY_B: return BUTTON_B;
        case GLFW_KEY_X: return BUTTON_X;
        case GLFW_KEY_Y: return BUTTON_Y;
        case GLFW_KEY_L: return BUTTON_L;
        case GLFW_KEY_R: return BUTTON_R;
        case GLFW_KEY_ENTER: return BUTTON_START;
        case GLFW_KEY_BACKSPACE: return BUTTON_SELECT;
        case GLFW_KEY_UP: return BUTTON_UP;
        case GLFW_KEY_DOWN: return BUTTON_DOWN;
        case GLFW_KEY_LEFT: return BUTTON_LEFT;
        case GLFW_KEY_RIGHT: return BUTTON_RIGHT;
        default: return 0;
    }
}

void Input::updateCirclePad() {
    // Use WASD for circle pad
    circlePad.x = 0.0f;
    circlePad.y = 0.0f;
    
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) circlePad.y = 1.0f;
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) circlePad.y = -1.0f;
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) circlePad.x = 1.0f;
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) circlePad.x = -1.0f;
}
