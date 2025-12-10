// src/main.cpp
#include <iostream>
#include <string>
#include "CPU.h"
#include "Memory.h"
#include "Peripherals.h"
#include "Debugger.h"
#include "ProgramLoader.h"

static void printUsage(const char* prog) {
    std::cout << "Usage: " << prog << " <program.hex> [--run]\n"
              << "  program.hex - текстовый файл с байтами в hex\n"
              << "  --run       - сразу выполнить без отладчика\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage(argv[0]);
        return 1;
    }

    std::string filename = argv[1];
    bool directRun = (argc >= 3 && std::string(argv[2]) == "--run");

    Memory mem;
    Peripherals periph;
    CPU cpu(mem, periph);
    periph.connectInterruptSink(&cpu);

    mem.clear();
    if (!loadHexProgram(filename, mem, 0x0000)) {
        return 1;
    }

    cpu.reset();

    if (directRun) {
        cpu.run();
        const auto& r = cpu.getRegisters();
        std::cout << "Program finished. Registers:\n";
        std::cout << "PC=" << std::hex << r.PC
                  << " SP=" << r.SP
                  << " FLAGS=" << r.FLAGS << std::dec << "\n";
        std::cout << "A=" << r.getReg(Reg16::A)
                  << " B=" << r.getReg(Reg16::B)
                  << " C=" << r.getReg(Reg16::C)
                  << " D=" << r.getReg(Reg16::D) << "\n";
    } else {
        Debugger dbg(cpu, mem, periph);
        dbg.repl();
    }

    return 0;
}