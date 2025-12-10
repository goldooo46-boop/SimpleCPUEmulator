// src/CPU.h
#pragma once
#include <cstdint>
#include <unordered_map>
#include <functional>
#include "Memory.h"
#include "Registers.h"
#include "Peripherals.h"
#include "Interrupts.h"

// Опкоды
enum Opcode : uint8_t {
    OP_NOP         = 0x00,
    OP_MOV_REG_IMM = 0x10, // [opcode][reg][imm_lo][imm_hi]
    OP_MOV_REG_REG = 0x11, // [opcode][dstReg][srcReg]
    OP_ADD_REG_REG = 0x20, // [opcode][dstReg][srcReg]
    OP_SUB_REG_REG = 0x21, // [opcode][dstReg][srcReg]
    OP_JMP         = 0x30, // [opcode][addr_lo][addr_hi]
    OP_JZ          = 0x31, // [opcode][addr_lo][addr_hi]
    OP_CALL        = 0x32, // [opcode][addr_lo][addr_hi]
    OP_RET         = 0x33, // [opcode]
    OP_IRET        = 0x34, // [opcode] - возврат из прерывания (доп. команда)
    OP_PUSH_REG    = 0x40, // [opcode][reg]
    OP_POP_REG     = 0x41, // [opcode][reg]
    OP_IN          = 0x50, // [opcode][reg][port]
    OP_OUT         = 0x51, // [opcode][port][reg]
    OP_HLT         = 0xFF  // [opcode]
};

class CPU : public IInterruptSink {
public:
    CPU(Memory& mem, Peripherals& periph);

    void reset();
    void step();          // одна инструкция
    void run();           // до HLT
    bool isHalted() const { return halted; }

    Registers& getRegisters() { return regs; }
    const Registers& getRegisters() const { return regs; }

    // IInterruptSink
    void requestInterrupt(uint8_t vector) override;

private:
    Memory& memory;
    Peripherals& periph;
    Registers regs;
    bool halted = false;

    bool interruptPending = false;
    uint8_t pendingVector = 0;

    std::unordered_map<uint8_t, std::function<void()>> opcodeHandlers;

    void initOpcodeHandlers();
    void updateFlagsAdd(uint16_t a, uint16_t b, uint32_t result);
    void updateFlagsSub(uint16_t a, uint16_t b, int32_t result);
    void handleInterrupts();
};