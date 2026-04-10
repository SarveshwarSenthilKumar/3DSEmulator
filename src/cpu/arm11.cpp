#include "cpu/arm11.h"
#include "memory/memory.h"
#include <iostream>

ARM11CPU::ARM11CPU(Memory* memory) : memory(memory), pc(0), cpsr(0), halted(false) {
    // Initialize registers (16 general purpose registers R0-R15)
    registers.resize(16, 0);
    
    // Set initial CPSR flags (ARM mode, user mode)
    cpsr = 0x10 | 0x80; // User mode, IRQ disabled
}

ARM11CPU::~ARM11CPU() {}

void ARM11CPU::reset() {
    // Reset all registers
    for (int i = 0; i < 16; i++) {
        registers[i] = 0;
    }
    
    // Reset PC to ROM start
    pc = Memory::ROM_START;
    cpsr = 0x10 | 0x80; // User mode, IRQ disabled
    halted = false;
}

void ARM11CPU::step() {
    if (halted) return;
    
    // Fetch instruction from memory
    uint32_t instruction = memory->read32(pc);
    
    // Execute instruction
    decodeAndExecute(instruction);
    
    // Increment PC (simplified - real ARM has variable instruction lengths)
    pc += 4;
}

void ARM11CPU::decodeAndExecute(uint32_t instruction) {
    // Decode instruction type (simplified ARM instruction set)
    uint32_t opcode = (instruction >> 25) & 0x7;
    
    switch (opcode) {
        case 0: // Data processing / ALU
            executeALU(instruction);
            break;
        case 1: // Memory operations
        case 2:
        case 3:
            executeMemory(instruction);
            break;
        case 5: // Branch operations
            executeBranch(instruction);
            break;
        default:
            // Unimplemented instruction
            std::cout << "Unimplemented instruction: 0x" << std::hex << instruction << std::endl;
            break;
    }
}

void ARM11CPU::executeALU(uint32_t instruction) {
    uint32_t opcode = (instruction >> 21) & 0xF;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t rm = instruction & 0xF;
    
    switch (opcode) {
        case 0: // AND
            registers[rd] = registers[rn] & registers[rm];
            break;
        case 1: // EOR
            registers[rd] = registers[rn] ^ registers[rm];
            break;
        case 2: // SUB
            registers[rd] = registers[rn] - registers[rm];
            break;
        case 3: // RSB
            registers[rd] = registers[rm] - registers[rn];
            break;
        case 4: // ADD
            registers[rd] = registers[rn] + registers[rm];
            break;
        case 8: // TST
            setFlags(registers[rn] & registers[rm]);
            break;
        case 9: // TEQ
            setFlags(registers[rn] ^ registers[rm]);
            break;
        case 10: // CMP
            setFlags(registers[rn] - registers[rm]);
            break;
        case 12: // ORR
            registers[rd] = registers[rn] | registers[rm];
            break;
        case 13: // MOV
            registers[rd] = registers[rm];
            break;
        default:
            std::cout << "Unimplemented ALU opcode: " << opcode << std::endl;
            break;
    }
}

void ARM11CPU::executeMemory(uint32_t instruction) {
    uint32_t isLoad = (instruction >> 20) & 1;
    uint32_t isByte = (instruction >> 22) & 1;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t offset = instruction & 0xFFF;
    
    uint32_t address = registers[rn] + offset;
    
    if (isLoad) {
        if (isByte) {
            registers[rd] = memory->read8(address);
        } else {
            registers[rd] = memory->read32(address);
        }
    } else {
        if (isByte) {
            memory->write8(address, registers[rd] & 0xFF);
        } else {
            memory->write32(address, registers[rd]);
        }
    }
}

void ARM11CPU::executeBranch(uint32_t instruction) {
    uint32_t link = (instruction >> 24) & 1;
    int32_t offset = (instruction & 0xFFFFFF) << 2;
    
    // Sign extend offset
    if (offset & 0x2000000) {
        offset |= 0xFC000000;
    }
    
    if (link) {
        registers[14] = pc + 4; // Save return address in LR
    }
    
    pc += offset;
}

uint32_t ARM11CPU::getRegister(int index) const {
    if (index >= 0 && index < 16) {
        return registers[index];
    }
    return 0;
}

void ARM11CPU::setRegister(int index, uint32_t value) {
    if (index >= 0 && index < 16) {
        registers[index] = value;
    }
}

void ARM11CPU::setFlags(uint32_t result, bool carry, bool overflow) {
    // Update CPSR flags (simplified)
    cpsr &= ~0xF0000000; // Clear N, Z, C, V flags
    
    if (result & 0x80000000) cpsr |= 0x80000000; // Negative flag
    if (result == 0) cpsr |= 0x40000000;         // Zero flag
    if (carry) cpsr |= 0x20000000;               // Carry flag
    if (overflow) cpsr |= 0x10000000;            // Overflow flag
}
