#ifndef WINDOW_H
#define WINDOW_H

#include <GLFW/glfw3.h>
#include <cstdint>

class GPU;

class Window {
public:
    Window();
    ~Window();
    
    bool initialize();
    void shutdown();
    
    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();
    GLFWwindow* getWindow() const { return window; }
    
    // Rendering
    void renderFrame(GPU* gpu);
    void clear();

private:
    GLFWwindow* window;
    
    // Window dimensions
    static const int WINDOW_WIDTH = 800;
    static const int WINDOW_HEIGHT = 600;
    
    // OpenGL setup
    bool initializeOpenGL();
    void setupViewport();
    
    // Texture handles for screens
    GLuint topScreenTexture;
    GLuint bottomScreenTexture;
    
    // Shader program
    GLuint shaderProgram;
    GLuint vertexShader;
    GLuint fragmentShader;
    
    // Rendering functions
    void createScreenTextures();
    void renderScreenToTexture(uint32_t* buffer, GLuint texture, int width, int height);
    void renderScreens();
    
    // Shader helpers
    GLuint compileShader(const char* source, GLenum type);
    GLuint createShaderProgram();
};

#endif // WINDOW_H
