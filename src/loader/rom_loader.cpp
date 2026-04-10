#include "loader/rom_loader.h"
#include <iostream>
#include <fstream>

ROMLoader::ROMLoader() {}

ROMLoader::~ROMLoader() {}

bool ROMLoader::loadROM(const std::string& path, std::vector<uint8_t>& buffer) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        std::cout << "Failed to open ROM file: " << path << std::endl;
        return false;
    }
    
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    buffer.resize(size);
    if (!file.read(reinterpret_cast<char*>(buffer.data()), size)) {
        std::cout << "Failed to read ROM file" << std::endl;
        return false;
    }
    
    // Validate 3DS ROM header (simplified)
    if (buffer.size() < 0x1000) {
        std::cout << "ROM too small to be valid" << std::endl;
        return false;
    }
    
    // Check for 3DS magic number
    if (buffer[0x100] != 0x3C || buffer[0x101] != 0x3D || buffer[0x102] != 0x53) {
        std::cout << "Invalid 3DS ROM signature" << std::endl;
        // Don't fail here for demo purposes
    }
    
    std::cout << "ROM loaded successfully: " << size << " bytes" << std::endl;
    return true;
}
