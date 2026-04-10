#ifndef SYSTEM_H
#define SYSTEM_H

#include <cstdint>
#include <memory>

class Memory;
class ARM11CPU;

class System {
public:
    System(Memory* memory, ARM11CPU* cpu);
    ~System();
    
    bool initialize();
    void reset();
    void update();
    
    // System services
    void handleSystemCall(uint32_t serviceId, uint32_t* args);
    
    // Timing
    uint64_t getTicks() const;
    void advanceTicks(uint64_t ticks);
    
    // Interrupt handling
    void requestInterrupt(uint32_t interrupt);
    void clearInterrupt(uint32_t interrupt);
    uint32_t getPendingInterrupts() const;

private:
    Memory* memory;
    ARM11CPU* cpu;
    
    uint64_t systemTicks;
    uint32_t pendingInterrupts;
    
    // System services
    void serviceSVC(uint32_t svcNumber);
    void serviceGSP();
    void serviceAPT();
    void serviceCFG();
    void serviceHID();
    
    // Memory management unit (simplified)
    struct MMU {
        uint32_t pageTable;
        bool enabled;
    } mmu;
    
    // Power management
    struct PowerManagement {
        bool topScreenEnabled;
        bool bottomScreenEnabled;
        bool wifiEnabled;
    } power;
};

#endif // SYSTEM_H
