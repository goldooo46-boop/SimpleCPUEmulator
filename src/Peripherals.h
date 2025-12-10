// src/Peripherals.h
#pragma once
#include <cstdint>
#include <array>
#include <iostream>
#include "Interrupts.h"

class Timer {
public:
    Timer();

    void setInterruptSink(IInterruptSink* sink);

    // регистра таймера по смещению (0..5) от базового порта
    void writeReg(uint8_t offset, uint8_t value);
    uint8_t readReg(uint8_t offset) const;

    void tick(); // вызывается каждый такт CPU

private:
    IInterruptSink* irqSink = nullptr;
    bool enabled = false;
    bool irqEnabled = false;
    uint8_t divider = 1;         // делитель (1..255)
    uint8_t prescalerCounter = 0;
    uint16_t reload = 0xFFFF;
    uint16_t counter = 0xFFFF;

    void reloadCounter();
};

class Peripherals {
public:
    Peripherals();

    uint8_t inPort(uint8_t port);
    void outPort(uint8_t port, uint8_t value);

    void tick();                       // вызывается из CPU
    void dumpGPIO() const;             // состояние LED-портов
    void connectInterruptSink(IInterruptSink* sink);

private:
    std::array<uint8_t, 256> ports{};
    Timer timer;

    bool isGpioOut(uint8_t port) const {
        return (port >= 0x20 && port <= 0x27);
    }
    bool isGpioIn(uint8_t port) const {
        return (port <= 0x07);
    }

    static constexpr uint8_t TIMER_BASE_PORT = 0x40; // 0x40..0x45
};