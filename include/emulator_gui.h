#ifndef EMULATOR_GUI_H
#define EMULATOR_GUI_H

#include <memory>
#include <string>

class ARM11CPU;
class Memory;
class System;
class SimpleWindow;

class GUIEmulator {
public:
    GUIEmulator();
    ~GUIEmulator();
    
    bool initialize();
    bool loadGame(const std::string& romPath);
    void run();
    void shutdown();

private:
    std::unique_ptr<ARM11CPU> cpu;
    std::unique_ptr<Memory> memory;
    std::unique_ptr<System> system;
    std::unique_ptr<SimpleWindow> window;
    
    bool isRunning;
    uint64_t instructionCount;
};

#endif // EMULATOR_GUI_H
