// src/Registers.h
#pragma once
#include <cstdint>
#include <array>

enum class Reg16 : uint8_t {
    A = 0,
    B = 1,
    C = 2,
    D = 3
};

enum FlagBits : uint16_t {
    FLAG_Z = 1 << 0, // zero
    FLAG_C = 1 << 1, // carry/borrow
    FLAG_O = 1 << 2, // overflow
    FLAG_I = 1 << 3  // interrupt enable
};

class Registers {
public:
    uint16_t PC = 0;
    uint16_t SP = 0xFFFE;
    uint16_t FLAGS = 0;

    uint16_t getReg(Reg16 r) const;
    void setReg(Reg16 r, uint16_t value);

    bool getFlag(uint16_t mask) const { return (FLAGS & mask) != 0; }
    void setFlag(uint16_t mask, bool value);

private:
    std::array<uint16_t, 4> gpr{}; // A,B,C,D
};