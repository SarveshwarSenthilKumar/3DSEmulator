#include "system/system.h"
#include "memory/memory.h"
#include "cpu/arm11.h"
#include <iostream>
#include <chrono>

System::System(Memory* memory, ARM11CPU* cpu) : memory(memory), cpu(cpu), systemTicks(0), pendingInterrupts(0) {
    mmu.pageTable = 0;
    mmu.enabled = false;
    
    power.topScreenEnabled = true;
    power.bottomScreenEnabled = true;
    power.wifiEnabled = false;
}

System::~System() {}

bool System::initialize() {
    systemTicks = 0;
    pendingInterrupts = 0;
    return true;
}

void System::reset() {
    systemTicks = 0;
    pendingInterrupts = 0;
    mmu.pageTable = 0;
    mmu.enabled = false;
    
    power.topScreenEnabled = true;
    power.bottomScreenEnabled = true;
    power.wifiEnabled = false;
}

void System::update() {
    // Update system timing
    advanceTicks(1);
    
    // Handle pending interrupts
    if (pendingInterrupts) {
        // In a real implementation, this would trigger interrupt handling
        // For now, just clear them
        pendingInterrupts = 0;
    }
}

void System::handleSystemCall(uint32_t serviceId, uint32_t* args) {
    // Handle various system services
    switch (serviceId) {
        case 0x01: // GSP (GPU service)
            serviceGSP();
            break;
        case 0x02: // APT (Application service)
            serviceAPT();
            break;
        case 0x03: // CFG (Configuration service)
            serviceCFG();
            break;
        case 0x04: // HID (Human Interface Device service)
            serviceHID();
            break;
        default:
            std::cout << "Unknown system service: 0x" << std::hex << serviceId << std::endl;
            break;
    }
}

void System::serviceSVC(uint32_t svcNumber) {
    // Handle SVC (Supervisor Call) instructions
    switch (svcNumber) {
        case 0x01: // Get thread handle
            cpu->setRegister(0, 1); // Return dummy thread handle
            break;
        case 0x02: // Create event
            cpu->setRegister(0, 0x1000); // Return dummy event handle
            break;
        case 0x03: // Wait synchronization
            // Simple wait implementation
            break;
        default:
            std::cout << "Unknown SVC call: 0x" << std::hex << svcNumber << std::endl;
            break;
    }
}

void System::serviceGSP() {
    // GPU service implementation
    std::cout << "GSP service called" << std::endl;
}

void System::serviceAPT() {
    // Application service implementation
    std::cout << "APT service called" << std::endl;
}

void System::serviceCFG() {
    // Configuration service implementation
    std::cout << "CFG service called" << std::endl;
}

void System::serviceHID() {
    // Human Interface Device service implementation
    std::cout << "HID service called" << std::endl;
}

uint64_t System::getTicks() const {
    return systemTicks;
}

void System::advanceTicks(uint64_t ticks) {
    systemTicks += ticks;
}

void System::requestInterrupt(uint32_t interrupt) {
    pendingInterrupts |= interrupt;
}

void System::clearInterrupt(uint32_t interrupt) {
    pendingInterrupts &= ~interrupt;
}

uint32_t System::getPendingInterrupts() const {
    return pendingInterrupts;
}
