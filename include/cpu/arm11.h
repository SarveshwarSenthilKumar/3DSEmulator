#ifndef ARM11_H
#define ARM11_H

#include <cstdint>
#include <vector>

class Memory;

class ARM11CPU {
public:
    ARM11CPU(Memory* memory);
    ~ARM11CPU();
    
    void reset();
    void step();
    void runInstruction();
    
    // Registers
    uint32_t getRegister(int index) const;
    void setRegister(int index, uint32_t value);
    
    uint32_t getPC() const { return pc; }
    void setPC(uint32_t value) { pc = value; }
    
    uint32_t getCPSR() const { return cpsr; }
    void setCPSR(uint32_t value) { cpsr = value; }
    
    // CPU state
    bool isHalted() const { return halted; }
    void setHalted(bool h) { halted = h; }

private:
    Memory* memory;
    
    // ARM registers (R0-R15)
    std::vector<uint32_t> registers;
    
    // Special registers
    uint32_t pc;        // Program Counter (R15)
    uint32_t cpsr;      // Current Program Status Register
    
    bool halted;
    
    // Instruction decoding
    void decodeAndExecute(uint32_t instruction);
    
    // Instruction types
    void executeALU(uint32_t instruction);
    void executeMemory(uint32_t instruction);
    void executeBranch(uint32_t instruction);
    
    // Helper functions
    uint32_t getImmediate(uint32_t instruction, bool isSigned = false);
    void setFlags(uint32_t result, bool carry = false, bool overflow = false);
};

#endif // ARM11_H
