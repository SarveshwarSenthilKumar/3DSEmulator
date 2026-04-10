#ifndef EMULATOR_CONSOLE_H
#define EMULATOR_CONSOLE_H

#include <memory>
#include <string>

class ARM11CPU;
class Memory;
class System;

class ConsoleEmulator {
public:
    ConsoleEmulator();
    ~ConsoleEmulator();
    
    bool initialize();
    bool loadGame(const std::string& romPath);
    void run();
    void shutdown();

private:
    std::unique_ptr<ARM11CPU> cpu;
    std::unique_ptr<Memory> memory;
    std::unique_ptr<System> system;
    
    bool isRunning;
    uint64_t instructionCount;
    
    void displayCPUState();
};

#endif // EMULATOR_CONSOLE_H
