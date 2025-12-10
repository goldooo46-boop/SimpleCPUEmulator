// src/Registers.cpp
#include "Registers.h"

uint16_t Registers::getReg(Reg16 r) const {
    return gpr[static_cast<uint8_t>(r)];
}

void Registers::setReg(Reg16 r, uint16_t value) {
    gpr[static_cast<uint8_t>(r)] = value;
}

void Registers::setFlag(uint16_t mask, bool value) {
    if (value) FLAGS |= mask;
    else FLAGS &= ~mask;
}