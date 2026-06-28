#include "decode.h"
#include "instructions.h"
#include "memory.h"

enum Mode { IMP, ACC, IMM, ZP, ZPX, ZPY, REL, ABS, ABX, ABY, IND, IZX, IZY };
enum Inst {
  I_NONE,
  I_ADC,
  I_AND,
  I_ASL,
  I_BCC,
  I_BCS,
  I_BEQ,
  I_BIT,
  I_BMI,
  I_BNE,
  I_BPL,
  I_BRK,
  I_BVC,
  I_BVS,
  I_CLC,
  I_CLD,
  I_CLI,
  I_CLV,
  I_CMP,
  I_CPX,
  I_CPY,
  I_DEC,
  I_DEX,
  I_DEY,
  I_EOR,
  I_INC,
  I_INX,
  I_INY,
  I_JMP,
  I_JSR,
  I_LDA,
  I_LDX,
  I_LDY,
  I_LSR,
  I_NOP,
  I_ORA,
  I_PHA,
  I_PHP,
  I_PLA,
  I_PLP,
  I_ROL,
  I_ROR,
  I_RTI,
  I_RTS,
  I_SBC,
  I_SEC,
  I_SED,
  I_SEI,
  I_STA,
  I_STX,
  I_STY,
  I_TAX,
  I_TAY,
  I_TSX,
  I_TXA,
  I_TXS,
  I_TYA
};

static const uint8_t op_mode[256] = {
    IMP, IZX, IMP, IMP, IMP, ZP,  ZP,  IMP, IMP, IMM, ACC, IMP, IMP, ABS, ABS,
    IMP, REL, IZY, IMP, IMP, IMP, ZPX, ZPX, IMP, IMP, ABY, IMP, IMP, IMP, ABX,
    ABX, IMP, ABS, IZX, IMP, IMP, ZP,  ZP,  ZP,  IMP, IMP, IMM, ACC, IMP, ABS,
    ABS, ABS, IMP, REL, IZY, IMP, IMP, IMP, ZPX, ZPX, IMP, IMP, ABY, IMP, IMP,
    IMP, ABX, ABX, IMP, IMP, IZX, IMP, IMP, IMP, ZP,  ZP,  IMP, IMP, IMM, ACC,
    IMP, ABS, ABS, ABS, IMP, REL, IZY, IMP, IMP, IMP, ZPX, ZPX, IMP, IMP, ABY,
    IMP, IMP, IMP, ABX, ABX, IMP, IMP, IZX, IMP, IMP, IMP, ZP,  ZP,  IMP, IMP,
    IMM, ACC, IMP, IND, ABS, ABS, IMP, REL, IZY, IMP, IMP, IMP, ZPX, ZPX, IMP,
    IMP, ABY, IMP, IMP, IMP, ABX, ABX, IMP, IMP, IZX, IMP, IMP, ZP,  ZP,  ZP,
    IMP, IMP, IMP, IMP, IMP, ABS, ABS, ABS, IMP, REL, IZY, IMP, IMP, ZPX, ZPX,
    ZPY, IMP, IMP, ABY, IMP, IMP, IMP, ABX, IMP, IMP, IMM, IZX, IMM, IMP, ZP,
    ZP,  ZP,  IMP, IMP, IMM, IMP, IMP, ABS, ABS, ABS, IMP, REL, IZY, IMP, IMP,
    ZPX, ZPX, ZPY, IMP, IMP, ABY, IMP, IMP, ABX, ABX, ABY, IMP, IMM, IZX, IMP,
    IMP, ZP,  ZP,  ZP,  IMP, IMP, IMM, IMP, IMP, ABS, ABS, ABS, IMP, REL, IZY,
    IMP, IMP, IMP, ZPX, ZPX, IMP, IMP, ABY, IMP, IMP, IMP, ABX, ABX, IMP, IMM,
    IZX, IMP, IMP, ZP,  ZP,  ZP,  IMP, IMP, IMM, IMP, IMP, ABS, ABS, ABS, IMP,
    REL, IZY, IMP, IMP, IMP, ZPX, ZPX, IMP, IMP, ABY, IMP, IMP, IMP, ABX, ABX,
    IMP,
};

static const uint8_t op_inst[256] = {
    I_BRK,  I_ORA,  I_NONE, I_NONE, I_NONE, I_ORA,  I_ASL,  I_NONE, I_PHP,
    I_ORA,  I_ASL,  I_NONE, I_NONE, I_ORA,  I_ASL,  I_NONE, I_BPL,  I_ORA,
    I_NONE, I_NONE, I_NONE, I_ORA,  I_ASL,  I_NONE, I_CLC,  I_ORA,  I_NONE,
    I_NONE, I_NONE, I_ORA,  I_ASL,  I_NONE, I_JSR,  I_AND,  I_NONE, I_NONE,
    I_BIT,  I_AND,  I_ROL,  I_NONE, I_PLP,  I_AND,  I_ROL,  I_NONE, I_BIT,
    I_AND,  I_ROL,  I_NONE, I_BMI,  I_AND,  I_NONE, I_NONE, I_NONE, I_AND,
    I_ROL,  I_NONE, I_SEC,  I_AND,  I_NONE, I_NONE, I_NONE, I_AND,  I_ROL,
    I_NONE, I_RTI,  I_EOR,  I_NONE, I_NONE, I_NONE, I_EOR,  I_LSR,  I_NONE,
    I_PHA,  I_EOR,  I_LSR,  I_NONE, I_JMP,  I_EOR,  I_LSR,  I_NONE, I_BVC,
    I_EOR,  I_NONE, I_NONE, I_NONE, I_EOR,  I_LSR,  I_NONE, I_CLI,  I_EOR,
    I_NONE, I_NONE, I_NONE, I_EOR,  I_LSR,  I_NONE, I_RTS,  I_ADC,  I_NONE,
    I_NONE, I_NONE, I_ADC,  I_ROR,  I_NONE, I_PLA,  I_ADC,  I_ROR,  I_NONE,
    I_JMP,  I_ADC,  I_ROR,  I_NONE, I_BVS,  I_ADC,  I_NONE, I_NONE, I_NONE,
    I_ADC,  I_ROR,  I_NONE, I_SEI,  I_ADC,  I_NONE, I_NONE, I_NONE, I_ADC,
    I_ROR,  I_NONE, I_NONE, I_STA,  I_NONE, I_NONE, I_STY,  I_STA,  I_STX,
    I_NONE, I_DEY,  I_NONE, I_TXA,  I_NONE, I_STY,  I_STA,  I_STX,  I_NONE,
    I_BCC,  I_STA,  I_NONE, I_NONE, I_STY,  I_STA,  I_STX,  I_NONE, I_TYA,
    I_STA,  I_TXS,  I_NONE, I_NONE, I_STA,  I_NONE, I_NONE, I_LDY,  I_LDA,
    I_LDX,  I_NONE, I_LDY,  I_LDA,  I_LDX,  I_NONE, I_TAY,  I_LDA,  I_TAX,
    I_NONE, I_LDY,  I_LDA,  I_LDX,  I_NONE, I_BCS,  I_LDA,  I_NONE, I_NONE,
    I_LDY,  I_LDA,  I_LDX,  I_NONE, I_CLV,  I_LDA,  I_TSX,  I_NONE, I_LDY,
    I_LDA,  I_LDX,  I_NONE, I_CPY,  I_CMP,  I_NONE, I_NONE, I_CPY,  I_CMP,
    I_DEC,  I_NONE, I_INY,  I_CMP,  I_DEX,  I_NONE, I_CPY,  I_CMP,  I_DEC,
    I_NONE, I_BNE,  I_CMP,  I_NONE, I_NONE, I_NONE, I_CMP,  I_DEC,  I_NONE,
    I_CLD,  I_CMP,  I_NONE, I_NONE, I_NONE, I_CMP,  I_DEC,  I_NONE, I_CPX,
    I_SBC,  I_NONE, I_NONE, I_CPX,  I_SBC,  I_INC,  I_NONE, I_INX,  I_SBC,
    I_NOP,  I_NONE, I_CPX,  I_SBC,  I_INC,  I_NONE, I_BEQ,  I_SBC,  I_NONE,
    I_NONE, I_NONE, I_SBC,  I_INC,  I_NONE, I_SED,  I_SBC,  I_NONE, I_NONE,
    I_NONE, I_SBC,  I_INC,  I_NONE,
};

void execute(CPU6502 *cpu, uint8_t opcode) {
  uint8_t mode = op_mode[opcode];
  uint8_t inst = op_inst[opcode];
  if (inst == I_NONE)
    return;

  uint16_t a = 0;
  uint8_t lo, hi;

  switch (mode) {
  case IMM:
    a = cpu->PC++;
    break;
  case ZP:
    a = read(cpu->PC++);
    break;
  case ZPX:
    a = (read(cpu->PC++) + cpu->X) & 0xFF;
    break;
  case ZPY:
    a = (read(cpu->PC++) + cpu->Y) & 0xFF;
    break;
  case REL:
    a = read(cpu->PC++);
    break;
  case ABS:
    lo = read(cpu->PC++);
    hi = read(cpu->PC++);
    a = lo | (hi << 8);
    break;
  case ABX:
    lo = read(cpu->PC++);
    hi = read(cpu->PC++);
    a = (lo | (hi << 8)) + cpu->X;
    break;
  case ABY:
    lo = read(cpu->PC++);
    hi = read(cpu->PC++);
    a = (lo | (hi << 8)) + cpu->Y;
    break;
  case IND: {
    lo = read(cpu->PC++);
    hi = read(cpu->PC++);
    uint16_t p = lo | (hi << 8);
    a = read(p) | (read((p & 0xFF00) | ((p + 1) & 0x00FF)) << 8);
    break;
  }
  case IZX: {
    uint16_t p = (read(cpu->PC++) + cpu->X) & 0xFF;
    a = read(p) | (read((p + 1) & 0xFF) << 8);
    break;
  }
  case IZY: {
    uint16_t p = read(cpu->PC++);
    a = (read(p) | (read((p + 1) & 0xFF) << 8)) + cpu->Y;
    break;
  }
  default:
    break;
  }

  // Function pointer tables
  typedef void (*FuncVal)(CPU6502 *, uint8_t);
  typedef void (*FuncAddr)(CPU6502 *, uint16_t);
  typedef void (*FuncNone)(CPU6502 *);

  static const FuncVal funcs_val[] = {
      [I_ADC] = ADC, [I_AND] = AND, [I_BCC] = BCC, [I_BCS] = BCS, [I_BEQ] = BEQ,
      [I_BIT] = BIT, [I_BMI] = BMI, [I_BNE] = BNE, [I_BPL] = BPL, [I_BVC] = BVC,
      [I_BVS] = BVS, [I_CMP] = CMP, [I_CPX] = CPX, [I_CPY] = CPY, [I_EOR] = EOR,
      [I_LDA] = LDA, [I_LDX] = LDX, [I_LDY] = LDY, [I_ORA] = ORA, [I_SBC] = SBC,
  };

  static const FuncAddr funcs_addr[] = {
      [I_DEC] = DEC, [I_INC] = INC, [I_JMP] = JMP, [I_JSR] = JSR,
      [I_STA] = STA, [I_STX] = STX, [I_STY] = STY,
  };

  static const FuncNone funcs_none[] = {
      [I_ASL] = ASL, [I_BRK] = BRK, [I_CLC] = CLC, [I_CLD] = CLD, [I_CLI] = CLI,
      [I_CLV] = CLV, [I_DEX] = DEX, [I_DEY] = DEY, [I_INX] = INX, [I_INY] = INY,
      [I_LSR] = LSR, [I_NOP] = NOP, [I_PHA] = PHA, [I_PHP] = PHP, [I_PLA] = PLA,
      [I_PLP] = PLP, [I_ROL] = ROL, [I_ROR] = ROR, [I_RTI] = RTI, [I_RTS] = RTS,
      [I_SEC] = SEC, [I_SED] = SED, [I_SEI] = SEI, [I_TAX] = TAX, [I_TAY] = TAY,
      [I_TSX] = TSX, [I_TXA] = TXA, [I_TXS] = TXS, [I_TYA] = TYA,
  };

  if (inst < sizeof(funcs_none) / sizeof(funcs_none[0]) && funcs_none[inst]) {
    funcs_none[inst](cpu);
  } else if (inst < sizeof(funcs_addr) / sizeof(funcs_addr[0]) &&
             funcs_addr[inst]) {
    funcs_addr[inst](cpu, a);
  } else if (inst < sizeof(funcs_val) / sizeof(funcs_val[0]) &&
             funcs_val[inst]) {
    if (mode == REL || mode == IMM) {
      funcs_val[inst](cpu, a);
    } else {
      funcs_val[inst](cpu, read(a));
    }
  }
}
