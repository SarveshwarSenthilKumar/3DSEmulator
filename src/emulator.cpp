#include "emulator.h"
#include "cpu/arm11.h"
#include "memory/memory.h"
#include "gpu/gpu.h"
#include "input/input.h"
#include "system/system.h"
#include "ui/window.h"
#include <iostream>

Emulator::Emulator() : isRunning(false) {}

Emulator::~Emulator() {
    shutdown();
}

bool Emulator::initialize() {
    std::cout << "Initializing 3DS Emulator..." << std::endl;
    
    // Initialize memory first
    memory = std::make_unique<Memory>();
    if (!memory->initialize()) {
        std::cerr << "Failed to initialize memory!" << std::endl;
        return false;
    }
    
    // Initialize CPU
    cpu = std::make_unique<ARM11CPU>(memory.get());
    cpu->reset();
    
    // Initialize GPU
    gpu = std::make_unique<GPU>(memory.get());
    if (!gpu->initialize()) {
        std::cerr << "Failed to initialize GPU!" << std::endl;
        return false;
    }
    
    // Initialize window
    window = std::make_unique<Window>();
    if (!window->initialize()) {
        std::cerr << "Failed to initialize window!" << std::endl;
        return false;
    }
    
    // Initialize input
    input = std::make_unique<Input>();
    if (!input->initialize(window->getWindow())) {
        std::cerr << "Failed to initialize input!" << std::endl;
        return false;
    }
    
    // Initialize system services
    system = std::make_unique<System>(memory.get(), cpu.get());
    if (!system->initialize()) {
        std::cerr << "Failed to initialize system!" << std::endl;
        return false;
    }
    
    std::cout << "Emulator initialized successfully!" << std::endl;
    return true;
}

bool Emulator::loadGame(const std::string& romPath) {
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

void Emulator::run() {
    std::cout << "Starting emulation loop..." << std::endl;
    isRunning = true;
    
    while (isRunning && !window->shouldClose()) {
        // Handle input
        input->update();
        
        // Check for exit key (ESC)
        if (input->justPressed(Input::BUTTON_SELECT)) {
            isRunning = false;
            break;
        }
        
        // Run CPU for a few instructions
        for (int i = 0; i < 1000 && isRunning; i++) {
            cpu->step();
            
            // Check for system calls or special conditions
            if (cpu->getPC() >= Memory::ROM_START + Memory::ROM_SIZE) {
                std::cout << "PC out of bounds, halting..." << std::endl;
                isRunning = false;
                break;
            }
        }
        
        // Update system services
        system->update();
        
        // Render frame
        gpu->renderFrame();
        window->renderFrame(gpu.get());
        
        // Handle window events
        window->pollEvents();
    }
    
    std::cout << "Emulation stopped." << std::endl;
}

void Emulator::shutdown() {
    isRunning = false;
    
    // Components are automatically cleaned up by unique_ptr destructors
    std::cout << "Emulator shutdown complete." << std::endl;
}
