#include "emulator_console.h"
#include "cpu/arm11.h"
#include "memory/memory.h"
#include "system/system.h"
#include <iostream>
#include <thread>
#include <chrono>

ConsoleEmulator::ConsoleEmulator() : isRunning(false), instructionCount(0) {}

ConsoleEmulator::~ConsoleEmulator() {
    shutdown();
}

bool ConsoleEmulator::initialize() {
    std::cout << "Initializing 3DS Emulator (Console Version)..." << std::endl;
    
    // Initialize memory first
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

bool ConsoleEmulator::loadGame(const std::string& romPath) {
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

void ConsoleEmulator::run() {
    std::cout << "\nStarting emulation loop..." << std::endl;
    std::cout << "CPU State will be displayed every 1000 instructions." << std::endl;
    std::cout << "----------------------------------------\n" << std::endl;
    
    isRunning = true;
    instructionCount = 0;
    
    while (isRunning) {
        // Run CPU for a few instructions
        for (int i = 0; i < 1000 && isRunning; i++) {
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
        
        // Display CPU state every 1000 instructions
        displayCPUState();
        
        // Small delay to make the output readable
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        
        // Stop after a reasonable number of instructions for the demo
        if (instructionCount > 50000) {
            std::cout << "\nDemo completed after " << instructionCount << " instructions." << std::endl;
            isRunning = false;
        }
    }
    
    std::cout << "\nEmulation stopped. Total instructions executed: " << instructionCount << std::endl;
}

void ConsoleEmulator::displayCPUState() {
    if (instructionCount % 1000 == 0) {
        std::cout << "[" << instructionCount << "] PC=0x" << std::hex << cpu->getPC() 
                  << " | R0=0x" << cpu->getRegister(0) 
                  << " R1=0x" << cpu->getRegister(1)
                  << " R2=0x" << cpu->getRegister(2)
                  << " | CPSR=0x" << cpu->getCPSR() << std::dec << std::endl;
    }
}

void ConsoleEmulator::shutdown() {
    isRunning = false;
    
    // Components are automatically cleaned up by unique_ptr destructors
    std::cout << "Emulator shutdown complete." << std::endl;
}
