// src/Debugger.cpp
#include "Debugger.h"
#include <iostream>
#include <sstream>
#include <iomanip>

Debugger::Debugger(CPU& c, Memory& m, Peripherals& p)
    : cpu(c), mem(m), periph(p) {}

uint16_t Debugger::parseHex(const std::string& s) {
    uint16_t v = 0;
    std::stringstream ss;
    ss << std::hex << s;
    ss >> v;
    return v;
}

void Debugger::cmdStep() {
    cpu.step();
    cmdDumpRegs();
}

void Debugger::cmdContinue() {
    while (!cpu.isHalted()) {
        uint16_t pc = cpu.getRegisters().PC;
        if (breakpoints.count(pc)) {
            std::cout << "Hit breakpoint at 0x"
                      << std::hex << pc << std::dec << "\n";
            cmdDumpRegs();
            break;
        }
        cpu.step();
    }
}

void Debugger::cmdBreak(const std::string& arg) {
    if (arg.empty()) {
        std::cout << "Usage: break <hex_addr>\n";
        return;
    }
    uint16_t addr = parseHex(arg);
    breakpoints.insert(addr);
    std::cout << "Breakpoint set at 0x"
              << std::hex << addr << std::dec << "\n";
}

void Debugger::cmdDumpRegs() {
    const auto& r = cpu.getRegisters();
    std::cout << std::hex << std::setfill('0');
    std::cout << "PC=" << std::setw(4) << r.PC
              << " SP=" << std::setw(4) << r.SP
              << " FLAGS=" << std::setw(4) << r.FLAGS << "\n";
    std::cout << "A=" << std::setw(4) << r.getReg(Reg16::A)
              << " B=" << std::setw(4) << r.getReg(Reg16::B)
              << " C=" << std::setw(4) << r.getReg(Reg16::C)
              << " D=" << std::setw(4) << r.getReg(Reg16::D)
              << std::dec << "\n";
}

void Debugger::cmdDumpMem(const std::string& a1, const std::string& a2) {
    if (a1.empty() || a2.empty()) {
        std::cout << "Usage: dump_mem <start_hex> <end_hex>\n";
        return;
    }
    uint16_t start = parseHex(a1);
    uint16_t end   = parseHex(a2);
    for (uint16_t addr = start; addr <= end; ++addr) {
        if ((addr - start) % 16 == 0) {
            std::cout << "\n0x" << std::hex << std::setw(4)
                      << addr << ": ";
        }
        std::cout << std::setw(2) << int(mem.read8(addr)) << " ";
    }
    std::cout << std::dec << "\n";
}

void Debugger::cmdInfoDevices() {
    periph.dumpGPIO();
}

void Debugger::repl() {
    std::string line;
    std::cout << "Commands: step, continue, break <addr>, dump_regs, "
                 "dump_mem <start> <end>, info_devices, quit\n";
    while (true) {
        std::cout << "(dbg) ";
        if (!std::getline(std::cin, line)) break;
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;
        if (cmd == "step" || cmd == "s") {
            cmdStep();
        } else if (cmd == "continue" || cmd == "c") {
            cmdContinue();
        } else if (cmd == "break") {
            std::string arg; iss >> arg;
            cmdBreak(arg);
        } else if (cmd == "dump_regs") {
            cmdDumpRegs();
        } else if (cmd == "dump_mem") {
            std::string a1, a2; iss >> a1 >> a2;
            cmdDumpMem(a1, a2);
        } else if (cmd == "info_devices") {
            cmdInfoDevices();
        } else if (cmd == "quit" || cmd == "q") {
            break;
        } else if (cmd.empty()) {
            continue;
        } else {
            std::cout << "Unknown command\n";
        }
    }
}