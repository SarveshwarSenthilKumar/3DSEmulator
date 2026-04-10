#include "gpu/gpu.h"
#include "memory/memory.h"
#include <iostream>

GPU::GPU(Memory* memory) : memory(memory) {
    topScreenBuffer.resize(TOP_SCREEN_WIDTH * TOP_SCREEN_HEIGHT);
    bottomScreenBuffer.resize(BOTTOM_SCREEN_WIDTH * BOTTOM_SCREEN_HEIGHT);
    
    state.frameBufferSelect = 0;
    state.displayControl = 0;
    state.topScreenEnabled = true;
    state.bottomScreenEnabled = true;
}

GPU::~GPU() {}

bool GPU::initialize() {
    // Clear screens to black
    clearScreen(topScreenBuffer.data(), 0x000000);
    clearScreen(bottomScreenBuffer.data(), 0x000000);
    return true;
}

void GPU::reset() {
    clearScreen(topScreenBuffer.data(), 0x000000);
    clearScreen(bottomScreenBuffer.data(), 0x000000);
    
    state.frameBufferSelect = 0;
    state.displayControl = 0;
    state.topScreenEnabled = true;
    state.bottomScreenEnabled = true;
}

void GPU::renderFrame() {
    if (state.topScreenEnabled) {
        renderTopScreen();
    }
    
    if (state.bottomScreenEnabled) {
        renderBottomScreen();
    }
}

void GPU::renderTopScreen() {
    // Simple demo rendering - create a gradient pattern
    for (int y = 0; y < TOP_SCREEN_HEIGHT; y++) {
        for (int x = 0; x < TOP_SCREEN_WIDTH; x++) {
            uint32_t color = ((x * 255) / TOP_SCREEN_WIDTH) | 
                           (((y * 255) / TOP_SCREEN_HEIGHT) << 8) | 
                           (128 << 16);
            topScreenBuffer[y * TOP_SCREEN_WIDTH + x] = color;
        }
    }
}

void GPU::renderBottomScreen() {
    // Simple demo rendering - create a different pattern
    for (int y = 0; y < BOTTOM_SCREEN_HEIGHT; y++) {
        for (int x = 0; x < BOTTOM_SCREEN_WIDTH; x++) {
            uint32_t color = (128 << 16) | 
                           ((x * 255) / BOTTOM_SCREEN_WIDTH) | 
                           (((y * 255) / BOTTOM_SCREEN_HEIGHT) << 8);
            bottomScreenBuffer[y * BOTTOM_SCREEN_WIDTH + x] = color;
        }
    }
}

void GPU::clearScreen(uint32_t* buffer, uint32_t color) {
    int size = (buffer == topScreenBuffer.data()) ? 
               (TOP_SCREEN_WIDTH * TOP_SCREEN_HEIGHT) : 
               (BOTTOM_SCREEN_WIDTH * BOTTOM_SCREEN_HEIGHT);
    
    for (int i = 0; i < size; i++) {
        buffer[i] = color;
    }
}

void GPU::writeRegister(uint32_t address, uint32_t value) {
    // GPU register handling (simplified)
    switch (address) {
        case 0x10400000: // Display control
            state.displayControl = value;
            break;
        case 0x10400004: // Framebuffer select
            state.frameBufferSelect = value;
            break;
        default:
            std::cout << "Unimplemented GPU register write: 0x" << std::hex << address << " = 0x" << value << std::endl;
            break;
    }
}

uint32_t GPU::readRegister(uint32_t address) {
    // GPU register reading (simplified)
    switch (address) {
        case 0x10400000: // Display control
            return state.displayControl;
        case 0x10400004: // Framebuffer select
            return state.frameBufferSelect;
        default:
            std::cout << "Unimplemented GPU register read: 0x" << std::hex << address << std::endl;
            return 0;
    }
}

void GPU::emulatePICA200() {
    // PICA200 GPU emulation (very simplified)
    // In a real emulator, this would handle vertex processing, 
    // fragment processing, and various GPU commands
    
    processVertexData();
    processFragmentData();
}

void GPU::processVertexData() {
    // Simplified vertex processing
    // Real implementation would handle transformation, lighting, etc.
}

void GPU::processFragmentData() {
    // Simplified fragment processing
    // Real implementation would handle texturing, blending, etc.
}
