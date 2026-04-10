#ifndef GPU_H
#define GPU_H

#include <cstdint>
#include <vector>

class Memory;

class GPU {
public:
    GPU(Memory* memory);
    ~GPU();
    
    bool initialize();
    void reset();
    void renderFrame();
    
    // Display dimensions
    static const int TOP_SCREEN_WIDTH = 400;
    static const int TOP_SCREEN_HEIGHT = 240;
    static const int BOTTOM_SCREEN_WIDTH = 320;
    static const int BOTTOM_SCREEN_HEIGHT = 240;
    
    // Framebuffer access
    uint32_t* getTopScreenBuffer() { return topScreenBuffer.data(); }
    uint32_t* getBottomScreenBuffer() { return bottomScreenBuffer.data(); }
    
    // GPU registers
    void writeRegister(uint32_t address, uint32_t value);
    uint32_t readRegister(uint32_t address);

private:
    Memory* memory;
    
    // Framebuffers
    std::vector<uint32_t> topScreenBuffer;
    std::vector<uint32_t> bottomScreenBuffer;
    
    // GPU state
    struct GPUState {
        uint32_t frameBufferSelect;
        uint32_t displayControl;
        bool topScreenEnabled;
        bool bottomScreenEnabled;
    } state;
    
    // Rendering functions
    void clearScreen(uint32_t* buffer, uint32_t color);
    void renderTopScreen();
    void renderBottomScreen();
    
    // PICA200 GPU emulation (simplified)
    void emulatePICA200();
    void processVertexData();
    void processFragmentData();
};

#endif // GPU_H
