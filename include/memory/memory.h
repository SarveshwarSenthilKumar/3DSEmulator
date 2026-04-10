#ifndef MEMORY_H
#define MEMORY_H

#include <cstdint>
#include <vector>
#include <string>

class Memory {
public:
    Memory();
    ~Memory();
    
    bool initialize();
    void reset();
    
    // Memory access
    uint8_t read8(uint32_t address);
    uint16_t read16(uint32_t address);
    uint32_t read32(uint32_t address);
    
    void write8(uint32_t address, uint8_t value);
    void write16(uint32_t address, uint16_t value);
    void write32(uint32_t address, uint32_t value);
    
    // ROM loading
    bool loadROM(const std::string& romPath);
    
    // Memory regions (3DS memory layout)
    static const uint32_t FCRAM_START = 0x20000000;
    static const uint32_t FCRAM_SIZE  = 0x8000000;   // 128MB
    
    static const uint32_t VRAM_START  = 0x18000000;
    static const uint32_t VRAM_SIZE   = 0x600000;    // 6MB
    
    static const uint32_t AXI_WRAM_START = 0x1FF80000;
    static const uint32_t AXI_WRAM_SIZE  = 0x80000;    // 512KB
    
    static const uint32_t DSP_RAM_START = 0x1FF00000;
    static const uint32_t DSP_RAM_SIZE  = 0x80000;     // 512KB
    
    static const uint32_t ROM_START   = 0x00000000;
    static const uint32_t ROM_SIZE    = 0x8000000;    // 128MB (max)

private:
    std::vector<uint8_t> fcram;      // Main memory
    std::vector<uint8_t> vram;       // Video memory
    std::vector<uint8_t> axi_wram;   // Work RAM
    std::vector<uint8_t> dsp_ram;    // DSP memory
    std::vector<uint8_t> rom;        // Game ROM
    
    // Memory mapping
    bool isValidAddress(uint32_t address) const;
    uint8_t* getMemoryPointer(uint32_t address);
    const uint8_t* getMemoryPointer(uint32_t address) const;
    
    // Memory protection
    bool isReadable(uint32_t address) const;
    bool isWritable(uint32_t address) const;
};

#endif // MEMORY_H
