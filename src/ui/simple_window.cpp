#include "ui/simple_window.h"
#include "gpu/gpu.h"
#include <iostream>
#include <windows.h>
#include <GL/gl.h>

SimpleWindow::SimpleWindow() : hwnd(nullptr), hdc(nullptr), hglrc(nullptr), gpu(nullptr) {}

SimpleWindow::~SimpleWindow() {
    shutdown();
}

bool SimpleWindow::initialize() {
    // Register window class
    WNDCLASSEXA wc = {};
    wc.cbSize = sizeof(WNDCLASSEXA);
    wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = GetModuleHandle(nullptr);
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)COLOR_WINDOW;
    wc.lpszClassName = "3DSEmulator";
    
    if (!RegisterClassExA(&wc)) {
        std::cerr << "Failed to register window class" << std::endl;
        return false;
    }
    
    // Create window
    hwnd = CreateWindowExA(
        0,
        "3DSEmulator",
        "3DS Emulator - GUI Version",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        800, 600,
        nullptr, nullptr,
        GetModuleHandle(nullptr),
        this
    );
    
    if (!hwnd) {
        std::cerr << "Failed to create window" << std::endl;
        return false;
    }
    
    // Setup OpenGL
    if (!setupOpenGL()) {
        return false;
    }
    
    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);
    
    return true;
}

void SimpleWindow::shutdown() {
    if (hglrc) {
        wglMakeCurrent(nullptr, nullptr);
        wglDeleteContext(hglrc);
        hglrc = nullptr;
    }
    
    if (hdc) {
        ReleaseDC(hwnd, hdc);
        hdc = nullptr;
    }
    
    if (hwnd) {
        DestroyWindow(hwnd);
        hwnd = nullptr;
    }
}

bool SimpleWindow::shouldClose() const {
    return !IsWindow(hwnd);
}

void SimpleWindow::swapBuffers() {
    if (hdc) {
        SwapBuffers(hdc);
    }
}

void SimpleWindow::pollEvents() {
    MSG msg;
    while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void SimpleWindow::renderFrame(GPU* gpu) {
    this->gpu = gpu;
    
    // Clear screen
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    // Draw 3DS screens
    drawScreens();
    
    swapBuffers();
}

bool SimpleWindow::setupOpenGL() {
    hdc = GetDC(hwnd);
    if (!hdc) return false;
    
    // Set pixel format
    PIXELFORMATDESCRIPTOR pfd = {};
    pfd.nSize = sizeof(PIXELFORMATDESCRIPTOR);
    pfd.nVersion = 1;
    pfd.dwFlags = PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_DOUBLEBUFFER;
    pfd.iPixelType = PFD_TYPE_RGBA;
    pfd.cColorBits = 24;
    pfd.cDepthBits = 16;
    
    int pixelFormat = ChoosePixelFormat(hdc, &pfd);
    if (!pixelFormat) return false;
    
    if (!SetPixelFormat(hdc, pixelFormat, &pfd)) return false;
    
    // Create OpenGL context
    hglrc = wglCreateContext(hdc);
    if (!hglrc) return false;
    
    if (!wglMakeCurrent(hdc, hglrc)) return false;
    
    // Setup viewport
    glViewport(0, 0, 800, 600);
    
    return true;
}

void SimpleWindow::drawScreens() {
    if (!gpu) return;
    
    // Draw top screen (400x240)
    glColor3f(0.2f, 0.2f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(-0.8f, 0.8f);
    glVertex2f(0.0f, 0.8f);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(-0.8f, 0.0f);
    glEnd();
    
    // Draw bottom screen (320x240)
    glColor3f(0.8f, 0.2f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.8f);
    glVertex2f(0.8f, 0.8f);
    glVertex2f(0.8f, 0.0f);
    glVertex2f(0.0f, 0.0f);
    glEnd();
    
    // Text rendering would require additional libraries
    // For now, just show colored rectangles representing the screens
}

LRESULT CALLBACK SimpleWindow::WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    SimpleWindow* window = nullptr;
    
    if (uMsg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = (CREATESTRUCT*)lParam;
        window = (SimpleWindow*)pCreate->lpCreateParams;
        SetWindowLongPtr(hwnd, GWLP_USERDATA, (LONG_PTR)window);
    } else {
        window = (SimpleWindow*)GetWindowLongPtr(hwnd, GWLP_USERDATA);
    }
    
    switch (uMsg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                PostQuitMessage(0);
            }
            return 0;
    }
    
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}
