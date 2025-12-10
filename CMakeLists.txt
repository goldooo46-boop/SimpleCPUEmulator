cmake_minimum_required(VERSION 3.10)

project(SimpleCPUEmulator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(emulator
    src/main.cpp
    src/CPU.cpp
    src/Memory.cpp
    src/Registers.cpp
    src/Peripherals.cpp
    src/Debugger.cpp
    src/ProgramLoader.cpp
)
