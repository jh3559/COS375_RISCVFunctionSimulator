#include <stdio.h>
#include <assert.h>
#include <fstream>
#include <iostream>
#include <string>

#include "MemoryStore.h"
#include "RegisterInfo.h"

// --------------------------------------------------------------------------
// Reg data structure
// --------------------------------------------------------------------------

union REGS {
    RegisterInfo reg;
    uint64_t registers[REG_SIZE] {0};
};

union REGS regData;

uint64_t PC;

// --------------------------------------------------------------------------
// Decode constants
// --------------------------------------------------------------------------

enum OPCODES {
    // I-type opcodes
    OP_INTIMM  = 0b0010011, // Integer ALU immediate instructions addi, slli, slti, sltiu, xori, srli, srai, ori, andi
    OP_LMEM = 0b0000011, // All load from memory instructions lb, lh, lw, ld, lbu, lhu, lwu
    OP_AUIPC = 0b0010111, // Add upper immediate to PC auipc
    OP_IW = 0b0011011, // Immediate word instructions addiw, slliw, srliw, sraiw
    OP_STORE = 0b0100011, // All store instructions sb, sh, sw, sd
    OP_INTREG = 0b0110011, // Integer ALU register instructions add, sub, sll, slt, sltu, xor, srl, sra, or, and
    OP_LUI = 0b0110111, // Load upper immediate lui
    OP_REGWORD = 0b0111011, // Register word instructions addw, subw, sllw, srlw, sraw
    OP_B = 0b1100011, // All branch instructions beq, bne, blt, bge, bltu, bgeu
    OP_JALR = 0b1100111, // Jump and link register (saving ret add), jalr
    OP_JAL = 0b1101111 // Jump and link, jal
};

enum FUNCT3 {
    // For integer ALU instructions
    FUNCT3_ADD  = 0b000, // add, sub, addi, addw, subw, addiw
    FUNCT3_SLL = 0b001, // sll, slli, sllw, slliw
    FUNCT3_SLT = 0b010, // slt, slti
    FUNCT3_SLTU = 0b011, // sltu, sltiu
    FUNCT3_XOR = 0b100, // xor, xori
    FUNCT3_SR = 0b101, // srl, sra, srli, srai, srlw, sraw, srliw, sraiw
    FUNCT3_OR = 0b110, // or, ori
    FUNCT3_AND = 0b111, // and, andi

    // For branch instructions
    FUNCT3_BEQ = 0b000, // beq
    FUNCT3_BNE = 0b001, // bne
    FUNCT3_BLT = 0b100, // blt
    FUNCT3_BGE = 0b101, // bge
    FUNCT3_BLTU = 0b110, // bltu
    FUNCT3_BGEU = 0b111, // bgeu

    // For load and store instructions
    FUNCT3_B = 0b000, // lb, sb
    FUNCT3_H = 0b001, // lh, sh
    FUNCT3_W = 0b010, // lw, sw
    FUNCT3_D = 0b011, // ld, sd
    FUNCT3_BU = 0b100, // lbu
    FUNCT3_HU = 0b101, // lhu
    FUNCT3_WU = 0b110, // lwu

    FUNCT3_JALR = 0b000 // jalr
};

enum RI_FUNCT7 {
    // for add/sub instruction
    FUNCT7_ADD = 0b0000000, // add
    FUNCT7_SUB = 0b0100000, // sub

    // for srl/sra instruction
    FUNCT7_SRL = 0b0000000, // srl
    FUNCT7_SRA = 0b0100000, // sra

    FUNCT7_NOTADDSUBSR = 0b0000000 // all the rest
};  

// --------------------------------------------------------------------------
// Bit-level manipulation helpers
// --------------------------------------------------------------------------

// TODO You may wish to declare some helper functions for bit extractions
// and sign extensions

// --------------------------------------------------------------------------
// Utilities
// --------------------------------------------------------------------------

// initialize memory with program binary
bool initMemory(char *programFile, MemoryStore *myMem);

// dump registers and memory
void dump(MemoryStore *myMem);

// --------------------------------------------------------------------------
// Simulation functions
// --------------------------------------------------------------------------

// The simulator maintains the following struct as it simulates 
// RISC-V instructions. Feel free to add more fields if needed.
struct Instruction {
    uint64_t PC = 0;
    uint64_t instruction = 0; // raw instruction binary

    bool     isHalt = false;
    bool     isLegal = false;
    bool     isNop = false;

    bool     readsMem = false;
    bool     writesMem = false;
    bool     doesArithLogic = false;
    bool     writesRd = false;
    bool     readsRs1 = false;
    bool     readsRs2 = false;

    uint64_t opcode = 0;
    uint64_t funct3 = 0;
    uint64_t funct7 = 0;
    uint64_t rd = 0;
    uint64_t rs1 = 0;
    uint64_t rs2 = 0;

    uint64_t nextPC = 0;

    uint64_t op1Val = 0;
    uint64_t op2Val = 0;

    uint64_t arithResult = 0;
    uint64_t memAddress = 0;
    uint64_t memResult = 0;
};

// The following functions are the core of the simulator. Your task is to
// complete these functions in sim.cpp. Do not modify their signatures.
// However, feel free to declare more functions if needed.

// There is no strict rule on what each function should do, but the
// following comments give suggestions.

// Get raw instruction bits from memory
Instruction simFetch(uint64_t PC, MemoryStore *myMem);

// Determine instruction opcode, funct, reg names, and what resources to use
Instruction simDecode(Instruction inst);

// Collect reg operands for arith or addr gen
Instruction simOperandCollection(Instruction inst, REGS regData);

// Resolve next PC whether +4 or branch/jump target
Instruction simNextPCResolution(Instruction inst);

// Perform arithmetic/logic operations
Instruction simArithLogic(Instruction inst);

// Generate memory address for load/store instructions
Instruction simAddrGen(Instruction inst);

// Perform memory access for load/store instructions
Instruction simMemAccess(Instruction inst, MemoryStore *myMem);

// Write back results to registers
Instruction simCommit(Instruction inst, REGS &regData);

// Simulate the whole instruction using functions above
Instruction simInstruction(uint64_t &PC, MemoryStore *myMem, REGS &regData);