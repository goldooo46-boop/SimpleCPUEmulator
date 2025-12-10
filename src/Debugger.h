// src/Debugger.h
#pragma once
#include <set>
#include <string>
#include "CPU.h"
#include "Memory.h"
#include "Peripherals.h"

class Debugger {
public:
    Debugger(CPU& cpu, Memory& mem, Peripherals& periph);

    void repl(); // цикл команд

private:
    CPU& cpu;
    Memory& mem;
    Peripherals& periph;
    std::set<uint16_t> breakpoints;

    void cmdStep();
    void cmdContinue();
    void cmdBreak(const std::string& arg);
    void cmdDumpRegs();
    void cmdDumpMem(const std::string& a1, const std::string& a2);
    void cmdInfoDevices();

    static uint16_t parseHex(const std::string& s);
};