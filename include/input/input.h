#ifndef INPUT_H
#define INPUT_H

#include <cstdint>
#include <GLFW/glfw3.h>

class Input {
public:
    Input();
    ~Input();
    
    bool initialize(GLFWwindow* window);
    void update();
    
    // Button states
    bool isPressed(uint32_t button) const;
    bool wasPressed(uint32_t button) const;
    bool justPressed(uint32_t button) const;
    bool justReleased(uint32_t button) const;
    
    // 3DS button mappings
    static const uint32_t BUTTON_A = 0x0001;
    static const uint32_t BUTTON_B = 0x0002;
    static const uint32_t BUTTON_X = 0x0004;
    static const uint32_t BUTTON_Y = 0x0008;
    static const uint32_t BUTTON_L = 0x0010;
    static const uint32_t BUTTON_R = 0x0020;
    static const uint32_t BUTTON_START = 0x0040;
    static const uint32_t BUTTON_SELECT = 0x0080;
    static const uint32_t BUTTON_UP = 0x0100;
    static const uint32_t BUTTON_DOWN = 0x0200;
    static const uint32_t BUTTON_LEFT = 0x0400;
    static const uint32_t BUTTON_RIGHT = 0x0800;
    
    // Touch screen
    struct TouchState {
        bool touching;
        float x, y;
    } touch;
    
    // Circle pad
    struct CirclePad {
        float x, y;
    } circlePad;

private:
    GLFWwindow* window;
    
    uint32_t currentButtons;
    uint32_t previousButtons;
    
    // Keyboard mapping callbacks
    static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
    static void cursorPositionCallback(GLFWwindow* window, double xpos, double ypos);
    
    // Static instance for callbacks
    static Input* instance;
    
    // Helper functions
    uint32_t mapKeyToButton(int key) const;
    void updateCirclePad();
};

#endif // INPUT_H
