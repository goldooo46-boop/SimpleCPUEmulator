// src/Interrupts.h
#pragma once
#include <cstdint>

class IInterruptSink {
public:
    virtual ~IInterruptSink() = default;
    virtual void requestInterrupt(uint8_t vector) = 0;
};

namespace InterruptVector {
    constexpr uint8_t TIMER0 = 0; // вектор прерывания таймера
}