#include "ui/window.h"
#include "gpu/gpu.h"
#include <iostream>
#include <GL/glew.h>

Window::Window() : window(nullptr), topScreenTexture(0), bottomScreenTexture(0),
                  shaderProgram(0), vertexShader(0), fragmentShader(0) {}

Window::~Window() {
    shutdown();
}

bool Window::initialize() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return false;
    }
    
    // Create window
    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "3DS Emulator", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return false;
    }
    
    glfwMakeContextCurrent(window);
    
    // Initialize GLEW
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW" << std::endl;
        return false;
    }
    
    if (!initializeOpenGL()) {
        return false;
    }
    
    setupViewport();
    createScreenTextures();
    
    return true;
}

void Window::shutdown() {
    if (topScreenTexture) glDeleteTextures(1, &topScreenTexture);
    if (bottomScreenTexture) glDeleteTextures(1, &bottomScreenTexture);
    if (shaderProgram) glDeleteProgram(shaderProgram);
    if (vertexShader) glDeleteShader(vertexShader);
    if (fragmentShader) glDeleteShader(fragmentShader);
    
    if (window) {
        glfwDestroyWindow(window);
        window = nullptr;
    }
    
    glfwTerminate();
}

bool Window::shouldClose() const {
    return glfwWindowShouldClose(window);
}

void Window::swapBuffers() {
    glfwSwapBuffers(window);
}

void Window::pollEvents() {
    glfwPollEvents();
}

void Window::renderFrame(GPU* gpu) {
    clear();
    
    // Update screen textures
    renderScreenToTexture(gpu->getTopScreenBuffer(), topScreenTexture, 
                         GPU::TOP_SCREEN_WIDTH, GPU::TOP_SCREEN_HEIGHT);
    renderScreenToTexture(gpu->getBottomScreenBuffer(), bottomScreenTexture, 
                         GPU::BOTTOM_SCREEN_WIDTH, GPU::BOTTOM_SCREEN_HEIGHT);
    
    // Render both screens
    renderScreens();
    
    swapBuffers();
}

void Window::clear() {
    glClear(GL_COLOR_BUFFER_BIT);
}

bool Window::initializeOpenGL() {
    // Create shaders
    const char* vertexShaderSource = R"(
        #version 330 core
        layout (location = 0) in vec2 aPos;
        layout (location = 1) in vec2 aTexCoord;
        out vec2 TexCoord;
        
        void main() {
            gl_Position = vec4(aPos, 0.0, 1.0);
            TexCoord = aTexCoord;
        }
    )";
    
    const char* fragmentShaderSource = R"(
        #version 330 core
        in vec2 TexCoord;
        out vec4 FragColor;
        uniform sampler2D screenTexture;
        
        void main() {
            FragColor = texture(screenTexture, TexCoord);
        }
    )";
    
    vertexShader = compileShader(vertexShaderSource, GL_VERTEX_SHADER);
    fragmentShader = compileShader(fragmentShaderSource, GL_FRAGMENT_SHADER);
    
    if (!vertexShader || !fragmentShader) {
        return false;
    }
    
    shaderProgram = createShaderProgram();
    if (!shaderProgram) {
        return false;
    }
    
    glEnable(GL_TEXTURE_2D);
    return true;
}

void Window::setupViewport() {
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
}

void Window::createScreenTextures() {
    // Create top screen texture
    glGenTextures(1, &topScreenTexture);
    glBindTexture(GL_TEXTURE_2D, topScreenTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, GPU::TOP_SCREEN_WIDTH, GPU::TOP_SCREEN_HEIGHT, 
                 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    // Create bottom screen texture
    glGenTextures(1, &bottomScreenTexture);
    glBindTexture(GL_TEXTURE_2D, bottomScreenTexture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, GPU::BOTTOM_SCREEN_WIDTH, GPU::BOTTOM_SCREEN_HEIGHT, 
                 0, GL_RGBA, GL_UNSIGNED_BYTE, nullptr);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
}

void Window::renderScreenToTexture(uint32_t* buffer, GLuint texture, int width, int height) {
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
}

void Window::renderScreens() {
    glUseProgram(shaderProgram);
    
    // Simple rendering - would need proper vertex buffers for real implementation
    // For now, just clear and show that the emulator is running
    glBegin(GL_QUADS);
    glColor3f(0.5f, 0.5f, 0.5f);
    glVertex2f(-0.5f, 0.5f);
    glVertex2f(0.5f, 0.5f);
    glVertex2f(0.5f, -0.5f);
    glVertex2f(-0.5f, -0.5f);
    glEnd();
}

GLuint Window::compileShader(const char* source, GLenum type) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compilation failed: " << infoLog << std::endl;
        glDeleteShader(shader);
        return 0;
    }
    
    return shader;
}

GLuint Window::createShaderProgram() {
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    
    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[512];
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "Shader program linking failed: " << infoLog << std::endl;
        glDeleteProgram(program);
        return 0;
    }
    
    return program;
}
