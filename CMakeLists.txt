cmake_minimum_required(VERSION 3.16)
project(3DSEmulator)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL (always available on Windows)
find_package(OpenGL REQUIRED)

# Try to find GLFW and GLEW
find_path(GLFW_INCLUDE_DIR GLFW/glfw3.h PATHS "C:/Program Files/GLFW/include" "C:/libs/glfw/include")
find_library(GLFW_LIBRARY glfw3 PATHS "C:/Program Files/GLFW/lib" "C:/libs/glfw/lib" "C:/Program Files/GLFW/lib64" "C:/libs/glfw/lib64")

find_path(GLEW_INCLUDE_DIR GL/glew.h PATHS "C:/Program Files/GLEW/include" "C:/libs/glew/include")
find_library(GLEW_LIBRARY glew32 PATHS "C:/Program Files/GLEW/lib" "C:/libs/glew/lib" "C:/Program Files/GLEW/lib64" "C:/libs/glew/lib64")

# If not found, try to download and build them
if(NOT GLFW_INCLUDE_DIR OR NOT GLFW_LIBRARY)
    message(STATUS "GLFW not found, will need to install manually")
    set(GLFW_INCLUDE_DIR "")
    set(GLFW_LIBRARY "")
endif()

if(NOT GLEW_INCLUDE_DIR OR NOT GLEW_LIBRARY)
    message(STATUS "GLEW not found, will need to install manually")
    set(GLEW_INCLUDE_DIR "")
    set(GLEW_LIBRARY "")
endif()

# Include directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${GLFW_INCLUDE_DIR})
include_directories(${GLEW_INCLUDE_DIR})

# Source files (GUI version with Windows native OpenGL)
set(SOURCES
    src/main_gui.cpp
    src/emulator_gui.cpp
    src/cpu/arm11.cpp
    src/memory/memory.cpp
    src/loader/rom_loader.cpp
    src/system/system.cpp
    src/ui/simple_window.cpp
)

# Create executable
add_executable(3ds_emulator_gui ${SOURCES})

# Link libraries
target_link_libraries(3ds_emulator_gui OpenGL::GL)

# Add Windows-specific libraries
if(WIN32)
    target_link_libraries(3ds_emulator_gui opengl32 gdi32 user32 kernel32)
endif()

# Copy assets
file(COPY ${PROJECT_SOURCE_DIR}/assets DESTINATION ${CMAKE_BINARY_DIR})
