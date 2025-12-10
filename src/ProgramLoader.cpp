// src/ProgramLoader.cpp
#include "ProgramLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool loadHexProgram(const std::string& filename, Memory& mem,
                    uint16_t baseAddress) {
    std::ifstream in(filename);
    if (!in) {
        std::cerr << "Cannot open file: " << filename << "\n";
        return false;
    }

    uint16_t addr = baseAddress;
    std::string token;

    while (in >> token) {
        // комментарии ; или #
        if (token[0] == ';' || token[0] == '#') {
            std::string dummy;
            std::getline(in, dummy);
            continue;
        }

        unsigned int value = 0;
        std::stringstream ss;
        ss << std::hex << token;
        ss >> value;
        if (ss.fail() || value > 0xFF) {
            std::cerr << "Bad byte in hex file: \"" << token << "\"\n";
            return false;
        }

        if (addr >= Memory::SIZE) {
            std::cerr << "Program too large, address overflow\n";
            return false;
        }

        mem.write8(addr++, static_cast<uint8_t>(value));
    }

    return true;
}