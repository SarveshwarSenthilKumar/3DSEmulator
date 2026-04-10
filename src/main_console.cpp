#include <iostream>
#include "emulator_console.h"

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "    3DS Emulator - Console Version     " << std::endl;
    std::cout << "========================================" << std::endl;
    
    ConsoleEmulator emulator;
    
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
    
    std::cout << "\nGame loaded successfully!" << std::endl;
    std::cout << "Starting emulation..." << std::endl;
    std::cout << "Press Ctrl+C to stop.\n" << std::endl;
    
    emulator.run();
    
    emulator.shutdown();
    return 0;
}
