// src/Peripherals.cpp
#include "Peripherals.h"

Timer::Timer() {
    reloadCounter();
}

void Timer::setInterruptSink(IInterruptSink* sink) {
    irqSink = sink;
}

void Timer::reloadCounter() {
    counter = reload;
}

void Timer::writeReg(uint8_t offset, uint8_t value) {
    switch (offset) {
    case 0: // CTRL
        enabled    = (value & 0x01) != 0;
        irqEnabled = (value & 0x02) != 0;
        break;
    case 1: // DIV
        divider = (value == 0) ? 1 : value;
        break;
    case 2: // RELOAD_LO
        reload = (reload & 0xFF00) | value;
        reloadCounter();
        break;
    case 3: // RELOAD_HI
        reload = (reload & 0x00FF) | (static_cast<uint16_t>(value) << 8);
        reloadCounter();
        break;
    case 4: // COUNT_LO (можно вручную задать)
        counter = (counter & 0xFF00) | value;
        break;
    case 5: // COUNT_HI
        counter = (counter & 0x00FF) | (static_cast<uint16_t>(value) << 8);
        break;
    default:
        break;
    }
}

uint8_t Timer::readReg(uint8_t offset) const {
    switch (offset) {
    case 0: { // CTRL
        uint8_t v = 0;
        if (enabled)    v |= 0x01;
        if (irqEnabled) v |= 0x02;
        return v;
    }
    case 1: // DIV
        return divider;
    case 2: // RELOAD_LO
        return static_cast<uint8_t>(reload & 0xFF);
    case 3: // RELOAD_HI
        return static_cast<uint8_t>((reload >> 8) & 0xFF);
    case 4: // COUNT_LO
        return static_cast<uint8_t>(counter & 0xFF);
    case 5: // COUNT_HI
        return static_cast<uint8_t>((counter >> 8) & 0xFF);
    default:
        return 0;
    }
}

void Timer::tick() {
    if (!enabled) return;

    prescalerCounter++;
    if (prescalerCounter < divider) return;
    prescalerCounter = 0;

    if (counter == 0) {
        // переполнение
        reloadCounter();
        if (irqEnabled && irqSink) {
            irqSink->requestInterrupt(InterruptVector::TIMER0);
        }
    } else {
        counter--;
    }
}

Peripherals::Peripherals() = default;

uint8_t Peripherals::inPort(uint8_t port) {
    // Регистры таймера: 0x40-0x45
    if (port >= TIMER_BASE_PORT && port <= TIMER_BASE_PORT + 5) {
        return timer.readReg(static_cast<uint8_t>(port - TIMER_BASE_PORT));
    }
    // Прочие порты
    return ports[port];
}

void Peripherals::outPort(uint8_t port, uint8_t value) {
    // Регистры таймера
    if (port >= TIMER_BASE_PORT && port <= TIMER_BASE_PORT + 5) {
        timer.writeReg(static_cast<uint8_t>(port - TIMER_BASE_PORT), value);
        return;
    }

    ports[port] = value;

    if (isGpioOut(port)) {
        std::cout << "LED port 0x" << std::hex << int(port)
                  << " = 0b";
        for (int i = 7; i >= 0; --i) {
            std::cout << ((value >> i) & 1);
        }
        std::cout << std::dec << "\n";
    }
}

void Peripherals::tick() {
    timer.tick();
}

void Peripherals::dumpGPIO() const {
    std::cout << "GPIO OUT (0x20-0x27):\n";
    for (uint8_t p = 0x20; p <= 0x27; ++p) {
        std::cout << "  Port 0x" << std::hex << int(p)
                  << " = 0x" << int(ports[p]) << std::dec << "\n";
    }
}

void Peripherals::connectInterruptSink(IInterruptSink* sink) {
    timer.setInterruptSink(sink);
}