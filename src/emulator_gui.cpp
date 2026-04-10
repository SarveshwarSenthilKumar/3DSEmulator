#include "emulator_gui.h"
#include "cpu/arm11.h"
#include "memory/memory.h"
#include "system/system.h"
#include "ui/simple_window.h"
#include <iostream>
#include <thread>
#include <chrono>

GUIEmulator::GUIEmulator() : isRunning(false), instructionCount(0), window(nullptr) {}

GUIEmulator::~GUIEmulator() {
    shutdown();
}

bool GUIEmulator::initialize() {
    std::cout << "Initializing 3DS Emulator (GUI Version)..." << std::endl;
    
    // Initialize window first
    window = std::make_unique<SimpleWindow>();
    if (!window->initialize()) {
        std::cerr << "Failed to initialize window!" << std::endl;
        return false;
    }
    
    // Initialize memory
    memory = std::make_unique<Memory>();
    if (!memory->initialize()) {
        std::cerr << "Failed to initialize memory!" << std::endl;
        return false;
    }
    
    // Initialize CPU
    cpu = std::make_unique<ARM11CPU>(memory.get());
    cpu->reset();
    
    // Initialize system services
    system = std::make_unique<System>(memory.get(), cpu.get());
    if (!system->initialize()) {
        std::cerr << "Failed to initialize system!" << std::endl;
        return false;
    }
    
    std::cout << "Emulator initialized successfully!" << std::endl;
    return true;
}

bool GUIEmulator::loadGame(const std::string& romPath) {
    std::cout << "Loading game: " << romPath << std::endl;
    
    if (!memory->loadROM(romPath)) {
        std::cerr << "Failed to load ROM!" << std::endl;
        return false;
    }
    
    // Reset CPU to start execution from ROM
    cpu->reset();
    
    std::cout << "Game loaded successfully!" << std::endl;
    return true;
}

void GUIEmulator::run() {
    std::cout << "\nStarting GUI emulation loop..." << std::endl;
    std::cout << "Window is open. Close window or press ESC to stop." << std::endl;
    
    isRunning = true;
    instructionCount = 0;
    
    while (isRunning && !window->shouldClose()) {
        // Handle window events
        window->pollEvents();
        
        // Run CPU for a few instructions
        for (int i = 0; i < 100 && isRunning; i++) {
            cpu->step();
            instructionCount++;
            
            // Check for system calls or special conditions
            if (cpu->getPC() >= Memory::ROM_START + Memory::ROM_SIZE) {
                std::cout << "PC out of bounds, halting..." << std::endl;
                isRunning = false;
                break;
            }
            
            // Check if CPU is halted
            if (cpu->isHalted()) {
                std::cout << "CPU halted, stopping emulation..." << std::endl;
                isRunning = false;
                break;
            }
        }
        
        // Update system services
        system->update();
        
        // Render frame (show 3DS screens)
        window->renderFrame(nullptr); // Pass nullptr for now since we don't have full GPU rendering
        
        // Small delay to prevent CPU hogging
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60 FPS
        
        // Stop after a reasonable number of instructions for the demo
        if (instructionCount > 100000) {
            std::cout << "\nDemo completed after " << instructionCount << " instructions." << std::endl;
            std::cout << "Keeping window open. Close it to exit." << std::endl;
            
            // Keep window open but stop CPU execution
            while (!window->shouldClose()) {
                window->pollEvents();
                window->renderFrame(nullptr);
                std::this_thread::sleep_for(std::chrono::milliseconds(16));
            }
            break;
        }
    }
    
    std::cout << "\nGUI emulation stopped. Total instructions executed: " << instructionCount << std::endl;
}

void GUIEmulator::shutdown() {
    isRunning = false;
    
    // Components are automatically cleaned up by unique_ptr destructors
    std::cout << "GUI Emulator shutdown complete." << std::endl;
}
