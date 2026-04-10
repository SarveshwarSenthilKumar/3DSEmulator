#include "memory/memory.h"
#include <fstream>
#include <iostream>
#include <cstring>

Memory::Memory() {}

Memory::~Memory() {}

bool Memory::initialize() {
    // Allocate memory regions
    fcram.resize(FCRAM_SIZE, 0);
    vram.resize(VRAM_SIZE, 0);
    axi_wram.resize(AXI_WRAM_SIZE, 0);
    dsp_ram.resize(DSP_RAM_SIZE, 0);
    rom.resize(ROM_SIZE, 0);
    
    return true;
}

void Memory::reset() {
    // Clear all memory regions
    std::fill(fcram.begin(), fcram.end(), 0);
    std::fill(vram.begin(), vram.end(), 0);
    std::fill(axi_wram.begin(), axi_wram.end(), 0);
    std::fill(dsp_ram.begin(), dsp_ram.end(), 0);
    std::fill(rom.begin(), rom.end(), 0);
}

uint8_t Memory::read8(uint32_t address) {
    if (!isReadable(address)) {
        std::cout << "Invalid read from address: 0x" << std::hex << address << std::endl;
        return 0;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    return ptr ? *ptr : 0;
}

uint16_t Memory::read16(uint32_t address) {
    if (!isReadable(address)) {
        std::cout << "Invalid read16 from address: 0x" << std::hex << address << std::endl;
        return 0;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    if (ptr) {
        return ptr[0] | (ptr[1] << 8);
    }
    return 0;
}

uint32_t Memory::read32(uint32_t address) {
    if (!isReadable(address)) {
        std::cout << "Invalid read32 from address: 0x" << std::hex << address << std::endl;
        return 0;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    if (ptr) {
        return ptr[0] | (ptr[1] << 8) | (ptr[2] << 16) | (ptr[3] << 24);
    }
    return 0;
}

void Memory::write8(uint32_t address, uint8_t value) {
    if (!isWritable(address)) {
        std::cout << "Invalid write to address: 0x" << std::hex << address << std::endl;
        return;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    if (ptr) {
        *ptr = value;
    }
}

void Memory::write16(uint32_t address, uint16_t value) {
    if (!isWritable(address)) {
        std::cout << "Invalid write16 to address: 0x" << std::hex << address << std::endl;
        return;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    if (ptr) {
        ptr[0] = value & 0xFF;
        ptr[1] = (value >> 8) & 0xFF;
    }
}

void Memory::write32(uint32_t address, uint32_t value) {
    if (!isWritable(address)) {
        std::cout << "Invalid write32 to address: 0x" << std::hex << address << std::endl;
        return;
    }
    
    uint8_t* ptr = getMemoryPointer(address);
    if (ptr) {
        ptr[0] = value & 0xFF;
        ptr[1] = (value >> 8) & 0xFF;
        ptr[2] = (value >> 16) & 0xFF;
        ptr[3] = (value >> 24) & 0xFF;
    }
}

bool Memory::loadROM(const std::string& romPath) {
    std::ifstream file(romPath, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cout << "Failed to open ROM file: " << romPath << std::endl;
        return false;
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    if (size > ROM_SIZE) {
        std::cout << "ROM too large: " << size << " bytes (max: " << ROM_SIZE << ")" << std::endl;
        return false;
    }
    
    if (!file.read(reinterpret_cast<char*>(rom.data()), size)) {
        std::cout << "Failed to read ROM file" << std::endl;
        return false;
    }
    
    std::cout << "Loaded ROM: " << size << " bytes" << std::endl;
    return true;
}

uint8_t* Memory::getMemoryPointer(uint32_t address) {
    if (address >= ROM_START && address < ROM_START + ROM_SIZE) {
        return rom.data() + (address - ROM_START);
    }
    if (address >= FCRAM_START && address < FCRAM_START + FCRAM_SIZE) {
        return fcram.data() + (address - FCRAM_START);
    }
    if (address >= VRAM_START && address < VRAM_START + VRAM_SIZE) {
        return vram.data() + (address - VRAM_START);
    }
    if (address >= AXI_WRAM_START && address < AXI_WRAM_START + AXI_WRAM_SIZE) {
        return axi_wram.data() + (address - AXI_WRAM_START);
    }
    if (address >= DSP_RAM_START && address < DSP_RAM_START + DSP_RAM_SIZE) {
        return dsp_ram.data() + (address - DSP_RAM_START);
    }
    
    return nullptr;
}

const uint8_t* Memory::getMemoryPointer(uint32_t address) const {
    return const_cast<Memory*>(this)->getMemoryPointer(address);
}

bool Memory::isValidAddress(uint32_t address) const {
    return (address >= ROM_START && address < ROM_START + ROM_SIZE) ||
           (address >= FCRAM_START && address < FCRAM_START + FCRAM_SIZE) ||
           (address >= VRAM_START && address < VRAM_START + VRAM_SIZE) ||
           (address >= AXI_WRAM_START && address < AXI_WRAM_START + AXI_WRAM_SIZE) ||
           (address >= DSP_RAM_START && address < DSP_RAM_START + DSP_RAM_SIZE);
}

bool Memory::isReadable(uint32_t address) const {
    return isValidAddress(address);
}

bool Memory::isWritable(uint32_t address) const {
    // ROM is not writable
    if (address >= ROM_START && address < ROM_START + ROM_SIZE) {
        return false;
    }
    return isValidAddress(address);
}
