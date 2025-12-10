// src/Memory.cpp
#include "Memory.h"

uint8_t Memory::read8(uint16_t addr) const {
    return data[addr];
}

void Memory::write8(uint16_t addr, uint8_t value) {
    data[addr] = value;
}

uint16_t Memory::read16(uint16_t addr) const {
    uint8_t lo = read8(addr);
    uint8_t hi = read8(addr + 1);
    return static_cast<uint16_t>(lo | (hi << 8));
}

void Memory::write16(uint16_t addr, uint16_t value) {
    write8(addr, static_cast<uint8_t>(value & 0xFF));
    write8(addr + 1, static_cast<uint8_t>((value >> 8) & 0xFF));
}

void Memory::clear() {
    data.fill(0);
}