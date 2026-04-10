# 3DS Emulator

A basic Nintendo 3DS emulator written in C++ with OpenGL rendering.

## Features

- ARM11 CPU core emulation
- Memory management system (FCRAM, VRAM, etc.)
- Basic GPU rendering with dual screen support
- Input handling (keyboard mapped to 3DS buttons)
- ROM loading support
- System services emulation

## Requirements

- CMake 3.16+
- C++17 compatible compiler
- OpenGL 3.3+
- GLFW3
- GLEW

## Building

### Windows

1. Install dependencies:
   ```bash
   # Using vcpkg (recommended)
   vcpkg install glfw3 glew opengl
   ```

2. Build the project:
   ```bash
   mkdir build
   cd build
   cmake .. -DCMAKE_TOOLCHAIN_FILE=[vcpkg-root]/scripts/buildsystems/vcpkg.cmake
   cmake --build .
   ```

3. Run the emulator:
   ```bash
   ./3ds_emulator
   # Or with a custom ROM:
   ./3ds_emulator path/to/rom.3ds
   ```

### Linux

1. Install dependencies:
   ```bash
   # Ubuntu/Debian
   sudo apt-get install cmake build-essential libglfw3-dev libglew-dev libgl1-mesa-dev
   
   # Fedora
   sudo dnf install cmake gcc-c++ glfw-devel glew-devel mesa-libGL-devel
   ```

2. Build:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Run:
   ```bash
   ./3ds_emulator
   ```

## Controls

- **A Button**: A key
- **B Button**: B key
- **X Button**: X key
- **Y Button**: Y key
- **L Button**: L key
- **R Button**: R key
- **Start**: Enter key
- **Select**: Backspace key
- **D-Pad**: Arrow keys
- **Circle Pad**: WASD keys
- **Touch Screen**: Mouse click and drag

## Test ROM

The emulator includes a simple test ROM (`assets/test_game.3ds`) that demonstrates basic ARM CPU functionality:

1. Loads the value 42 into R0
2. Loads the value 24 into R1
3. Adds them (R2 = 66)
4. Enters a loop that counts down from 42 to 0

## Architecture

The emulator is structured as follows:

- **CPU**: ARM11 processor with basic instruction set
- **Memory**: Simulates 3DS memory layout (FCRAM, VRAM, etc.)
- **GPU**: Renders top (400x240) and bottom (320x240) screens
- **Input**: Maps keyboard/mouse to 3DS controls
- **System**: Basic OS and system services emulation
- **UI**: OpenGL-based window management

## Limitations

This is a basic educational emulator with many limitations:

- Simplified ARM instruction set (not all instructions implemented)
- Basic GPU emulation (no 3D rendering yet)
- Limited system services
- No sound emulation
- No real cartridge decryption
- Limited compatibility with commercial games

## Contributing

This project is primarily educational. Feel free to submit issues or pull requests to improve the emulator.

## License

MIT License - see LICENSE file for details.
