#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "emulator.h"

int main(int argc, char* argv[]) {
    std::cout << "3DS Emulator Starting..." << std::endl;
    
    Emulator emulator;
    
    if (!emulator.initialize()) {
        std::cerr << "Failed to initialize emulator!" << std::endl;
        return -1;
    }
    
    // Load a test ROM or use the one provided as argument
    std::string romPath = "assets/test_game.3ds";
    if (argc > 1) {
        romPath = argv[1];
    }
    
    if (!emulator.loadGame(romPath)) {
        std::cerr << "Failed to load game: " << romPath << std::endl;
        return -1;
    }
    
    std::cout << "Game loaded successfully!" << std::endl;
    std::cout << "Starting emulation..." << std::endl;
    
    emulator.run();
    
    emulator.shutdown();
    return 0;
}
