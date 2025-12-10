// src/CPU.cpp
#include "CPU.h"
#include <iostream>

static constexpr uint16_t TIMER0_ISR_ADDRESS = 0x0100; // адрес обработчика таймера

CPU::CPU(Memory& mem, Peripherals& p)
    : memory(mem), periph(p) {
    initOpcodeHandlers();
}

void CPU::reset() {
    halted = false;
    regs.PC = 0x0000;
    regs.SP = 0xFFFE;
    regs.FLAGS = 0;
    interruptPending = false;
    pendingVector = 0;
}

void CPU::updateFlagsAdd(uint16_t a, uint16_t b, uint32_t result) {
    uint16_t r16 = static_cast<uint16_t>(result & 0xFFFF);
    regs.setFlag(FLAG_Z, r16 == 0);
    regs.setFlag(FLAG_C, result > 0xFFFF);
    bool sa = (a & 0x8000) != 0;
    bool sb = (b & 0x8000) != 0;
    bool sr = (r16 & 0x8000) != 0;
    regs.setFlag(FLAG_O, (sa == sb) && (sa != sr));
}

void CPU::updateFlagsSub(uint16_t a, uint16_t b, int32_t result) {
    uint16_t r16 = static_cast<uint16_t>(result & 0xFFFF);
    regs.setFlag(FLAG_Z, r16 == 0);
    regs.setFlag(FLAG_C, a < b);
    bool sa = (a & 0x8000) != 0;
    bool sb = (b & 0x8000) != 0;
    bool sr = (r16 & 0x8000) != 0;
    regs.setFlag(FLAG_O, (sa != sb) && (sa != sr));
}

void CPU::initOpcodeHandlers() {
    opcodeHandlers[OP_NOP] = [this]() {
        // ничего
    };

    opcodeHandlers[OP_HLT] = [this]() {
        halted = true;
    };

    opcodeHandlers[OP_MOV_REG_IMM] = [this]() {
        uint8_t regId = memory.read8(regs.PC++);
        uint16_t imm = memory.read16(regs.PC);
        regs.PC += 2;
        regs.setReg(static_cast<Reg16>(regId), imm);
    };

    opcodeHandlers[OP_MOV_REG_REG] = [this]() {
        uint8_t dst = memory.read8(regs.PC++);
        uint8_t src = memory.read8(regs.PC++);
        uint16_t val = regs.getReg(static_cast<Reg16>(src));
        regs.setReg(static_cast<Reg16>(dst), val);
    };

    opcodeHandlers[OP_ADD_REG_REG] = [this]() {
        uint8_t dst = memory.read8(regs.PC++);
        uint8_t src = memory.read8(regs.PC++);
        uint16_t a = regs.getReg(static_cast<Reg16>(dst));
        uint16_t b = regs.getReg(static_cast<Reg16>(src));
        uint32_t r = static_cast<uint32_t>(a) + b;
        uint16_t r16 = static_cast<uint16_t>(r & 0xFFFF);
        regs.setReg(static_cast<Reg16>(dst), r16);
        updateFlagsAdd(a, b, r);
    };

    opcodeHandlers[OP_SUB_REG_REG] = [this]() {
        uint8_t dst = memory.read8(regs.PC++);
        uint8_t src = memory.read8(regs.PC++);
        uint16_t a = regs.getReg(static_cast<Reg16>(dst));
        uint16_t b = regs.getReg(static_cast<Reg16>(src));
        int32_t r = static_cast<int32_t>(a) - static_cast<int32_t>(b);
        uint16_t r16 = static_cast<uint16_t>(r & 0xFFFF);
        regs.setReg(static_cast<Reg16>(dst), r16);
        updateFlagsSub(a, b, r);
    };

    opcodeHandlers[OP_JMP] = [this]() {
        uint16_t addr = memory.read16(regs.PC);
        regs.PC = addr;
    };

    opcodeHandlers[OP_JZ] = [this]() {
        uint16_t addr = memory.read16(regs.PC);
        regs.PC += 2;
        if (regs.getFlag(FLAG_Z)) {
            regs.PC = addr;
        }
    };

    opcodeHandlers[OP_CALL] = [this]() {
        uint16_t addr = memory.read16(regs.PC);
        regs.PC += 2;
        regs.SP -= 2;
        memory.write16(regs.SP, regs.PC); // сохранение адреса возврата
        regs.PC = addr;
    };

    opcodeHandlers[OP_RET] = [this]() {
        uint16_t retAddr = memory.read16(regs.SP);
        regs.SP += 2;
        regs.PC = retAddr;
    };

    opcodeHandlers[OP_IRET] = [this]() {
        // POP FLAGS
        uint16_t flags = memory.read16(regs.SP);
        regs.SP += 2;
        regs.FLAGS = flags;
        // POP PC
        uint16_t pc = memory.read16(regs.SP);
        regs.SP += 2;
        regs.PC = pc;
    };

    opcodeHandlers[OP_PUSH_REG] = [this]() {
        uint8_t r = memory.read8(regs.PC++);
        uint16_t val = regs.getReg(static_cast<Reg16>(r));
        regs.SP -= 2;
        memory.write16(regs.SP, val);
    };

    opcodeHandlers[OP_POP_REG] = [this]() {
        uint8_t r = memory.read8(regs.PC++);
        uint16_t val = memory.read16(regs.SP);
        regs.SP += 2;
        regs.setReg(static_cast<Reg16>(r), val);
    };

    opcodeHandlers[OP_IN] = [this]() {
        uint8_t r = memory.read8(regs.PC++);
        uint8_t port = memory.read8(regs.PC++);
        uint8_t val = periph.inPort(port);
        regs.setReg(static_cast<Reg16>(r), val); // верхние 8 бит = 0
    };

    opcodeHandlers[OP_OUT] = [this]() {
        uint8_t port = memory.read8(regs.PC++);
        uint8_t r = memory.read8(regs.PC++);
        uint16_t val = regs.getReg(static_cast<Reg16>(r));
        periph.outPort(port, static_cast<uint8_t>(val & 0xFF));
    };
}

void CPU::step() {
    if (halted) return;

    uint8_t opcode = memory.read8(regs.PC++);
    auto it = opcodeHandlers.find(opcode);
    if (it == opcodeHandlers.end()) {
        std::cerr << "Unknown opcode 0x" << std::hex << int(opcode)
                  << " at PC=0x" << (regs.PC - 1) << std::dec << "\n";
        halted = true;
        return;
    }

    it->second();       // выполнить команду
    periph.tick();      // такт периферии
    handleInterrupts(); // обработка прерываний после инструкции
}

void CPU::run() {
    while (!halted) {
        step();
    }
}

void CPU::requestInterrupt(uint8_t vector) {
    // простая модель: запоминаем последний запрос
    interruptPending = true;
    pendingVector = vector;
}

void CPU::handleInterrupts() {
    if (!interruptPending) return;
    if (!regs.getFlag(FLAG_I)) return; // прерывания запрещены

    interruptPending = false;

    // Сохранить PC и FLAGS на стеке
    regs.SP -= 2;
    memory.write16(regs.SP, regs.PC);    // push PC
    regs.SP -= 2;
    memory.write16(regs.SP, regs.FLAGS); // push FLAGS

    // Запретить вложенные прерывания
    regs.setFlag(FLAG_I, false);

    switch (pendingVector) {
    case InterruptVector::TIMER0:
        regs.PC = TIMER0_ISR_ADDRESS;
        break;
    default:
        break;
    }
}