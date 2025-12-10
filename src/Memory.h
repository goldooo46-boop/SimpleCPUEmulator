// src/Memory.h
#pragma once
#include <array>
#include <cstdint>

class Memory {
public:
    static constexpr size_t SIZE = 65536;

    uint8_t  read8(uint16_t addr) const;
    void     write8(uint16_t addr, uint8_t value);

    uint16_t read16(uint16_t addr) const;
    void     write16(uint16_t addr, uint16_t value);

    void clear();

private:
    std::array<uint8_t, SIZE> data{};
};