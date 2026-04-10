#ifndef EMULATOR_H
#define EMULATOR_H

#include <memory>
#include <string>

class ARM11CPU;
class Memory;
class GPU;
class Input;
class System;
class Window;

class Emulator {
public:
    Emulator();
    ~Emulator();
    
    bool initialize();
    bool loadGame(const std::string& romPath);
    void run();
    void shutdown();

private:
    std::unique_ptr<ARM11CPU> cpu;
    std::unique_ptr<Memory> memory;
    std::unique_ptr<GPU> gpu;
    std::unique_ptr<Input> input;
    std::unique_ptr<System> system;
    std::unique_ptr<Window> window;
    
    bool isRunning;
};

#endif // EMULATOR_H
