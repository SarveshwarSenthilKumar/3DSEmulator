#include <iostream>
#include "emulator_gui.h"

int main(int argc, char* argv[]) {
    std::cout << "========================================" << std::endl;
    std::cout << "    3DS Emulator - GUI Version       " << std::endl;
    std::cout << "========================================" << std::endl;
    
    GUIEmulator emulator;
    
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
    std::cout << "Starting GUI emulation..." << std::endl;
    std::cout << "Press ESC or close window to exit.\n" << std::endl;
    
    emulator.run();
    
    emulator.shutdown();
    return 0;
}
