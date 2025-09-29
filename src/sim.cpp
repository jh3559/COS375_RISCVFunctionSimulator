#include "sim.h"

using namespace std;

// RV64I without csr, environment, or fence instructions

//           31          25 24 20 19 15 14    12 11          7 6      0
// R  type: | funct7       | rs2 | rs1 | funct3 | rd          | opcode |
// I  type: | imm[11:0]          | rs1 | funct3 | rd          | opcode |
// S  type: | imm[11:5]    | rs2 | rs1 | funct3 | imm[4:0]    | opcode |
// SB type: | imm[12|10:5] | rs2 | rs1 | funct3 | imm[4:1|11] | opcode |
// U  type: | imm[31:12]                        | rd          | opcode |
// UJ type: | imm[20|10:1|11|19:12]             | rd          | opcode |

// initialize memory with program binary
bool initMemory(char *programFile, MemoryStore *myMem) {
    // open instruction file
    ifstream infile;
    infile.open(programFile, ios::binary | ios::in);

    if (!infile.is_open()) {
        fprintf(stderr, "\tError open input file\n");
        return false;
    }

    // get length of the file and read instruction file into a buffer
    infile.seekg(0, ios::end);
    int length = infile.tellg();
    infile.seekg (0, ios::beg);

    char *buf = new char[length];
    infile.read(buf, length);
    infile.close();

    int memLength = length / sizeof(buf[0]);
    int i;
    for (i = 0; i < memLength; i++) {
        myMem->setMemValue(i * BYTE_SIZE, buf[i], BYTE_SIZE);
    }

    return true;
}

// dump registers and memory
void dump(MemoryStore *myMem) {

    dumpRegisterState(regData.reg);
    dumpMemoryState(myMem);
}

// TODO All functions below (except main) are incomplete.
// Only ADDI is implemented. Your task is to complete these functions.

// Get raw instruction bits from memory
Instruction simFetch(uint64_t PC, MemoryStore *myMem) {
    // fetch current instruction
    uint64_t instruction;
    myMem->getMemValue(PC, instruction, WORD_SIZE);
    instruction = (uint32_t)instruction;

    Instruction inst;
    inst.PC = PC;
    inst.instruction = instruction;
    return inst;
}

// half way done (Done?)
// Determine instruction opcode, funct, reg names, and what resources to use
Instruction simDecode(Instruction inst) {
    inst.opcode = inst.instruction & 0b1111111;
    inst.funct3 = inst.instruction >> 12 & 0b111;
    inst.rd = inst.instruction >> 7 & 0b11111;
    inst.rs1 = inst.instruction >> 15 & 0b11111;

    if (inst.instruction == 0xfeedfeed) {
        inst.isHalt = true;
        return inst; // halt instruction
    }
    if (inst.instruction == 0x00000013) {
        inst.isNop = true;
        return inst; // NOP instruction
    }
    inst.isLegal = true; // assume legal unless proven otherwise

    switch (inst.opcode) {
        case OP_INTIMM:
            inst.doesArithLogic = true;
            inst.writesRd = true;
            inst.readsRs1 = true;
            break;
        case OP_LMEM:
            inst.readsMem = true;
            inst.readsRs1 = true;
            inst.writesRd = true;
            break;
        case OP_INTREG:
            // all have funct7
            inst.funct7 =  inst.instruction >> 25 & 0b1111111;
            inst.doesArithLogic = true;
            inst.writesRd = true;
            inst.readsRs1 = true;
            inst.readsRs2 = true;
            break;
        case OP_REGWORD:
            // all have funct7
            inst.funct7 =  inst.instruction >> 25 & 0b1111111;
            inst.doesArithLogic = true;
            inst.writesRd = true;
            inst.readsRs1 = true;
            inst.readsRs2 = true;
            break;
        case OP_IW:
            inst.doesArithLogic = true;
            inst.writesRd = true;
            inst.readsRs1 = true;
            break;

        // rest unfinished
        case OP_B:
            inst.readsRs1 = true;
            inst.readsRs2 = true;
            break;
        case OP_STORE:
            inst.writesMem = true;
            inst.readsRs1 = true;
            inst.readsRs2 = true;
            break;
        case OP_AUIPC:
            inst.doesArithLogic = true;
            inst.writesRd = true;
            break;
        case OP_JAL:
            inst.writesRd = true;
            break;
        case OP_JALR:
            inst.readsRs1 = true;
            inst.writesRd = true;
            break;
        case OP_LUI:
            inst.doesArithLogic = true;
            inst.writesRd = true;
            break;

        default:
            inst.isLegal = false;
    }
    return inst;
}

// Collect reg operands for arith or addr gen 
Instruction simOperandCollection(Instruction inst, REGS regData) {
    
    if (inst.readsRs1) inst.op1Val = regData.registers[inst.rs1];
    if (inst.readsRs2) inst.op2Val = regData.registers[inst.rs2];
    return inst;
}

// Resolve next PC: +4 or branch/jump target
Instruction simNextPCResolution(Instruction inst) {
    uint64_t imm;

    if (inst.opcode == OP_B) {
        imm = inst.instruction >> 8 & 0b1111;
        imm |= (inst.instruction >> 25 & 0b111111) << 5;
        imm |= (inst.instruction >> 7 & 0b1) << 11;
        imm |= (inst.instruction >> 31 & 0b1) << 12;
        imm = (imm & 0x1000) ? (imm | 0xFFFFFFFFFFFE000) : imm;
        switch(inst.funct3) {
            case FUNCT3_BEQ:
                if ((int64_t) inst.op1Val == (int64_t) inst.op2Val) inst.nextPC = inst.PC + imm;
                break;
            case FUNCT3_BNE:
                if ((int64_t) inst.op1Val != (int64_t) inst.op2Val) inst.nextPC = inst.PC + imm;
                break;
            case FUNCT3_BLT:
                if ((int64_t) inst.op1Val < (int64_t) inst.op2Val) inst.nextPC = inst.PC + imm;
                break;
            case FUNCT3_BGE:
                if ((int64_t) inst.op1Val >= (int64_t) inst.op2Val) inst.nextPC = inst.PC + imm;
                break;
            case FUNCT3_BLTU:
                if (inst.op1Val < inst.op2Val) inst.nextPC = inst.PC + imm;
                break;
            case FUNCT3_BGEU:
                if (inst.op1Val >= inst.op2Val) inst.nextPC = inst.PC + imm;
        }
    } else if (inst.opcode == OP_JAL) {
        imm = inst.instruction >> 12 & 0xFFFFF;
        imm = (imm & 0x80000000) ? (imm | 0xFFFFFFFF00000000) : imm;
        inst.nextPC = inst.PC + imm;
    } else if (inst.opcode == OP_JALR) {
        imm = inst.instruction >> 20 & 0xFFF;
        imm = (imm & 0x800) ? (imm | 0xFFFFFFFFFFFFF000) : imm;
        inst.nextPC = (inst.op1Val + imm) & ~1;
    } else inst.nextPC = inst.PC + 4;
    return inst;
}

// Perform arithmetic/logic operations (NOTE: srai and srli distinguishes by first 6 bits not 7)
Instruction simArithLogic(Instruction inst) {
    uint64_t imm12  = inst.instruction >> 20 & 0xFFF;
    
    if (inst.doesArithLogic){
        switch(inst.opcode) {
            case OP_INTIMM:
                uint64_t sext_imm12 = (imm12 & 0x800) ? (imm12 | 0xFFFFFFFFFFFFF000) : imm12;
                if (inst.funct3 == FUNCT3_ADD) inst.arithResult = inst.op1Val + sext_imm12;
                else if (inst.funct3 == FUNCT3_SLL) inst.arithResult = inst.op1Val << (sext_imm12 & 0b111111);
                else if (inst.funct3 == FUNCT3_SLT) inst.arithResult = (int64_t) inst.op1Val < (int64_t) sext_imm12;
                else if (inst.funct3 == FUNCT3_SLTU) inst.arithResult = inst.op1Val <  sext_imm12;
                else if (inst.funct3 == FUNCT3_XOR) inst.arithResult = inst.op1Val ^ sext_imm12;
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRL) inst.arithResult = inst.op1Val >> (sext_imm12 & 0b111111);
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRA) inst.arithResult = (int64_t) inst.op1Val >> (sext_imm12 & 0b111111);
                else if (inst.funct3 == FUNCT3_OR) inst.arithResult = inst.op1Val | sext_imm12;
                else inst.arithResult = inst.op1Val & sext_imm12;
                break;
            case OP_IW:
                uint32_t sext_imm12 = (imm12 & 0x800) ? (imm12 | 0xFFFFF000) : imm12;
                uint32_t op1w = inst.op1Val & 0xFFFFFFFF;
                uint32_t temp;
                if (inst.funct3 == FUNCT3_ADD) temp = op1w + sext_imm12;
                else if (inst.funct3 == FUNCT3_SLL) temp = op1w << (sext_imm12 & 0b111111);
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRA) temp = (int32_t) op1w >> (sext_imm12 & 0b11111);
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRL) temp = op1w >> (sext_imm12 & 0b11111);
                inst.arithResult = (temp & 0x80000000) ? (temp | 0xFFFFFFFF00000000) : temp;
                break;
            case OP_INTREG:
                if (inst.funct3 == FUNCT3_ADD && inst.funct7 == FUNCT7_ADD) inst.arithResult = inst.op1Val + inst.op2Val;
                else if (inst.funct3 == FUNCT3_ADD && inst.funct7 == FUNCT7_SUB) inst.arithResult = inst.op1Val - inst.op2Val;
                else if (inst.funct3 == FUNCT3_SLL) inst.arithResult = inst.op1Val << (inst.op2Val & 0b111111);
                else if (inst.funct3 == FUNCT3_SLT) inst.arithResult = (int64_t) inst.op1Val < (int64_t) inst.op2Val;
                else if (inst.funct3 == FUNCT3_SLTU) inst.arithResult = inst.op1Val < inst.op2Val;
                else if (inst.funct3 == FUNCT3_XOR) inst.arithResult = inst.op1Val ^ inst.op2Val;
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRA) inst.arithResult = (int64_t) inst.op1Val >> (inst.op2Val & 0b111111);
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRL) inst.arithResult = inst.op1Val >> (inst.op2Val & 0b111111);
                else if (inst.funct3 == FUNCT3_OR) inst.arithResult = inst.op1Val | inst.op2Val;
                else inst.arithResult = inst.op1Val & inst.op2Val;
                break;
            case OP_REGWORD:
                uint32_t op1w = inst.op1Val & 0xFFFFFFFF;
                uint32_t op2w = inst.op2Val & 0xFFFFFFFF;
                uint32_t temp;
                if (inst.funct3 == FUNCT3_ADD && inst.funct7 == FUNCT7_ADD) temp = op1w + op2w;
                else if (inst.funct3 == FUNCT3_ADD && inst.funct7 == FUNCT7_SUB) temp = op1w - op2w;
                else if (inst.funct3 == FUNCT3_SLL) temp = op1w << (op2w & 0b11111);
                else if (inst.funct3 == FUNCT3_SR && inst.funct7 == FUNCT7_SRL) temp = op1w >> (op2w & 0b11111); 
                else temp = (int32_t) op1w >> (op2w & 0b11111) ;
                inst.arithResult = (temp & 0x80000000) ? (temp | 0xFFFFFFFF00000000) : temp;
                break;
            case OP_LUI:
                uint64_t imm20  = inst.instruction >> 12 & 0xFFFFF;
                uint32_t temp = imm20 << 12;
                inst.arithResult = (temp & 0x80000000) ? (temp | 0xFFFFFFFF00000000) : temp;
                break;
            case OP_AUIPC:
                uint64_t imm20  = inst.instruction >> 12 & 0xFFFFF;
                uint32_t temp = imm20 << 12;
                inst.arithResult = (temp & 0x80000000) ? (temp | 0xFFFFFFFF00000000) : temp;
                inst.arithResult += inst.PC; 
                break;
            default: // for JALR and JAL
                inst.arithResult = PC + 4;
        }
    } 
    return inst;
}

// Generate memory address for load/store instructions
Instruction simAddrGen(Instruction inst) {
    if(inst.readsMem) {
        uint64_t imm  = inst.instruction >> 20 & 0xFFF;
        imm = (imm & 0x800) ? (imm | 0xFFFFFFFFFFFFF000) : imm;
        inst.memAddress = inst.op1Val + imm;
    } else if (inst.writesMem) {
        uint64_t imm = (inst.instruction >> 7 & 0b11111) | ((inst.instruction >> 25 & 0b1111111) << 5);
        imm = (imm & 0x800) ? (imm | 0xFFFFFFFFFFFFF000) : imm;
        inst.memAddress = inst.op1Val + imm;
    }
    return inst;
}

uint64_t signExtend(uint64_t value, int bits) {
    uint64_t sign_bit = 1ULL << (bits - 1);
    if (value & sign_bit) {
        return value | (~((1ULL << bits) - 1));
    }
    return value;
}

// Perform memory access for load/store instructions
Instruction simMemAccess(Instruction inst, MemoryStore *myMem) {
    if (inst.readsMem) {
        switch (inst.funct3) {
            case FUNCT3_B:  // LB (load byte, sign-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, BYTE_SIZE);
                inst.memResult = signExtend(inst.memResult & 0xFF, 8);
                break;
            case FUNCT3_H:  // LH (load halfword, sign-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, HALF_SIZE);
                inst.memResult = signExtend(inst.memResult & 0xFFFF, 16);
                break;
            case FUNCT3_W:  // LW (load word, sign-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, WORD_SIZE);
                inst.memResult = signExtend(inst.memResult & 0xFFFFFFFF, 32);
                break;
            case FUNCT3_D:  // LD (load doubleword)
                myMem->getMemValue(inst.memAddress, inst.memResult, DOUBLE_SIZE);
                break;
            case FUNCT3_BU: // LBU (load byte, zero-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, BYTE_SIZE);
                inst.memResult = inst.memResult & 0xFF;
                break;
            case FUNCT3_HU: // LHU (load halfword, zero-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, HALF_SIZE);
                inst.memResult = inst.memResult & 0xFFFF;
                break;
            case FUNCT3_WU: // LWU (load word, zero-extended)
                myMem->getMemValue(inst.memAddress, inst.memResult, WORD_SIZE);
                inst.memResult = inst.memResult & 0xFFFFFFFF;
                break;
        }
    } else if (inst.writesMem) {
        switch (inst.funct3) {
            case FUNCT3_B:  // SB (store byte)
                myMem->setMemValue(inst.memAddress, inst.op2Val & 0xFF, BYTE_SIZE);
                break;
            case FUNCT3_H:  // SH (store halfword)
                myMem->setMemValue(inst.memAddress, inst.op2Val & 0xFFFF, HALF_SIZE);
                break;
            case FUNCT3_W:  // SW (store word)
                myMem->setMemValue(inst.memAddress, inst.op2Val & 0xFFFFFFFF, WORD_SIZE);
                break;
            case FUNCT3_D:  // SD (store doubleword)
                myMem->setMemValue(inst.memAddress, inst.op2Val, DOUBLE_SIZE);
                break;
        }
    }
    return inst;
}

// Write back results to registers
Instruction simCommit(Instruction inst, REGS &regData) {

    if (inst.writesRd && inst.rd != 0) { // x0 is always zero
        if (inst.readsMem) {
            regData.registers[inst.rd] = inst.memResult;
        } else if (inst.doesArithLogic) {
            regData.registers[inst.rd] = inst.arithResult;
        }
    }
    // Ensure x0 remains zero
    regData.registers[0] = 0;
    return inst;
}

// Simulate the whole instruction using functions above
Instruction simInstruction(uint64_t &PC, MemoryStore *myMem, REGS &regData) {
    Instruction inst = simFetch(PC, myMem);
    inst = simDecode(inst);
    if (!inst.isLegal || inst.isHalt) return inst;
    inst = simOperandCollection(inst, regData);
    inst = simNextPCResolution(inst);
    inst = simArithLogic(inst);
    inst = simAddrGen(inst);
    inst = simMemAccess(inst, myMem);
    inst = simCommit(inst, regData);
    PC = inst.nextPC;
    return inst;
}

int main(int argc, char** argv) {

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <instruction_file>\n", argv[0]);
        return -1;
    }

    // initialize memory store with buffer contents
    MemoryStore *myMem = createMemoryStore();
    if (!initMemory(argv[1], myMem)) {
        fprintf(stderr, "Failed to initialize memory with program binary.\n");
        return -1;
    }

    // initialize registers and program counter
    regData.reg = {};
    PC = 0;
    bool err = false;
    
    // start simulation
    while (!err) {
        Instruction inst = simInstruction(PC, myMem, regData);
        if (inst.isHalt) {
            // Normal dump and exit
            dump(myMem);
            return 0;
        }
        if (!inst.isLegal) {
            fprintf(stderr, "Illegal instruction encountered at PC: 0x%lx\n", inst.PC);
            err = true;
        }
    }

    // dump and exit with error
    dump(myMem);
    exit(127);
    return -1;
}
