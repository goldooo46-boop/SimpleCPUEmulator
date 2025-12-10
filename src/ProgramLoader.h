// src/ProgramLoader.h
#pragma once
#include <string>
#include <cstdint>
#include "Memory.h"

bool loadHexProgram(const std::string& filename, Memory& mem,
                    uint16_t baseAddress = 0x0000);