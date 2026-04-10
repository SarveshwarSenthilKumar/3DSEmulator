#ifndef SIMPLE_WINDOW_H
#define SIMPLE_WINDOW_H

#include <windows.h>
#include <GL/gl.h>

class GPU;

class SimpleWindow {
public:
    SimpleWindow();
    ~SimpleWindow();
    
    bool initialize();
    void shutdown();
    
    bool shouldClose() const;
    void swapBuffers();
    void pollEvents();
    
    void renderFrame(GPU* gpu);

private:
    HWND hwnd;
    HDC hdc;
    HGLRC hglrc;
    GPU* gpu;
    
    bool setupOpenGL();
    void drawScreens();
    
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);
};

#endif // SIMPLE_WINDOW_H
