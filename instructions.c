#include "instructions.h"
#include "cpu.h"
#include "memory.h"
#include <stdint.h>
#include <sys/types.h>

void ADC(CPU6502 *cpu, uint8_t val) {
  uint16_t result = cpu->ACC + val + (cpu->Flags & 1);
  uint8_t small_result = result & 0xFF;
  uint8_t overflow =
      ((val ^ small_result) & (cpu->ACC ^ small_result) & 0x80) != 0;

  cpu->ACC = small_result;
  // recalculate C,V,Z,N
  cpu->Flags = (cpu->Flags & 0x3C) | (cpu->ACC & 0x80) | (overflow << 6) |
               (cpu->ACC == 0 << 1) | ((result & 0x100) > 0);
  return;
}

void AND(CPU6502 *cpu, uint8_t val) {
  cpu->ACC = cpu->ACC & val;
  // Only Z and N
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void ASL(CPU6502 *cpu) {
  uint8_t carry = cpu->ACC & 0x80;
  uint8_t val = cpu->ACC << 1;
  // N,Z,C
  cpu->Flags =
      (cpu->Flags & 0x7C) | (val & 0x80) | ((val == 0) << 1) | (carry >> 7);
  return;
}

void BCC(CPU6502 *cpu, uint8_t val) {
  if (!(cpu->Flags & 0x01)) {
    cpu->PC += (int8_t)val;
  }
  return;
}

void BCS(CPU6502 *cpu, uint8_t val) {
  if ((cpu->Flags & 0x01)) {
    cpu->PC += (int8_t)val;
  }
  return;
}

void BEQ(CPU6502 *cpu, uint8_t val) {
  if (cpu->Flags & 0x02) {
    cpu->PC += (int8_t)val;
  }
  return;
}
void BNE(CPU6502 *cpu, uint8_t val) {
  if (!(cpu->Flags & 0x02)) {
    cpu->PC += (int8_t)val;
  }
  return;
}
void BMI(CPU6502 *cpu, uint8_t val) {
  if (cpu->Flags & 0x80) {
    cpu->PC += (int8_t)val;
  }
  return;
}
void BPL(CPU6502 *cpu, uint8_t val) {
  if (!(cpu->Flags & 0x80)) {
    cpu->PC += (int8_t)val;
  }
  return;
}

void BIT(CPU6502 *cpu, uint8_t val) {
  cpu->Flags =
      (cpu->Flags & 0x3D) | (val & 0xC0) | (((cpu->ACC & val) == 0) << 1);
  return;
}

void BRK(CPU6502 *cpu) {
  write(0x0100 + cpu->SP, (cpu->PC + 2) >> 8);
  cpu->SP--;
  write(0x0100 + cpu->SP, (cpu->PC + 2) & 0xFF);
  cpu->SP--;
  write(0x0100 + cpu->SP, cpu->Flags | 0x10);
  cpu->SP--;

  cpu->Flags |= 0x04;
  uint8_t lo = read(0xFFFE);
  uint8_t hi = read(0xFFFF);
  cpu->PC = (hi << 8) | lo;

  return;
}

void BVC(CPU6502 *cpu, uint8_t val) {
  if (!(cpu->Flags & 0x40)) {
    cpu->PC += (int8_t)val;
  }
  return;
}
void BVS(CPU6502 *cpu, uint8_t val) {
  if (cpu->Flags & 0x40) {
    cpu->PC += (int8_t)val;
  }
  return;
}

void CLC(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags & 0xFE;
  return;
}
void CLD(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags & 0xF7;
  return;
}
void CLI(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags & 0xFB;
  return;
}

void CLV(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags & 0xBF;
  return;
}

void CMP(CPU6502 *cpu, uint8_t val) {
  uint8_t temp = cpu->ACC - val;
  cpu->Flags = (cpu->Flags & 0x7C) | (temp & 0x80) | ((temp == 0) << 1) |
               (cpu->ACC >= val);

  return;
}
void CPX(CPU6502 *cpu, uint8_t val) {
  uint8_t temp = cpu->X - val;
  cpu->Flags = (cpu->Flags & 0x7C) | (temp & 0x80) | ((temp == 0) << 1) |
               (cpu->X >= val);

  return;
}
void CPY(CPU6502 *cpu, uint8_t val) {
  uint8_t temp = cpu->Y - val;
  cpu->Flags = (cpu->Flags & 0x7C) | (temp & 0x80) | ((temp == 0) << 1) |
               (cpu->Y >= val);

  return;
}

void DEC(CPU6502 *cpu, uint16_t addr) {
  uint8_t val = read(addr);
  val--;
  write(addr, val);
  cpu->Flags = (cpu->Flags & 0x7D) | (val & 0x80) | ((val == 0) << 1);
  return;
}
void INC(CPU6502 *cpu, uint16_t addr) {
  uint8_t val = read(addr);
  val++;
  write(addr, val);
  cpu->Flags = (cpu->Flags & 0x7D) | (val & 0x80) | ((val == 0) << 1);
  return;
}

void DEX(CPU6502 *cpu) {
  cpu->X--;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->X & 0x80) | ((cpu->X == 0) << 1);
  return;
}
void INX(CPU6502 *cpu) {
  cpu->X++;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->X & 0x80) | ((cpu->X == 0) << 1);
  return;
}

void DEY(CPU6502 *cpu) {
  cpu->Y--;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->Y & 0x80) | ((cpu->Y == 0) << 1);
  return;
}
void INY(CPU6502 *cpu) {
  cpu->Y++;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->Y & 0x80) | ((cpu->Y == 0) << 1);
  return;
}

void EOR(CPU6502 *cpu, uint8_t val) {
  cpu->ACC = cpu->ACC ^ val;
  cpu->Flags = (cpu->Flags & 0x7E) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void ORA(CPU6502 *cpu, uint8_t val) {
  cpu->ACC = cpu->ACC | val;
  cpu->Flags = (cpu->Flags & 0x7E) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void JMP(CPU6502 *cpu, uint16_t val) {
  cpu->PC = val;
  return;
}

void JSR(CPU6502 *cpu, uint16_t val) {
  uint16_t return_addr = cpu->PC - 1;
  write(0x0100 + cpu->SP, return_addr >> 8);
  cpu->SP--;
  write(0x0100 + cpu->SP, return_addr & 0xFF);
  cpu->SP--;

  cpu->PC = val;

  return;
}

void LDA(CPU6502 *cpu, uint8_t val) {
  cpu->ACC = val;
  cpu->Flags = (cpu->Flags & 0x7C) | (val & 0x80) | ((val == 0) << 1);
  return;
}

void LDX(CPU6502 *cpu, uint8_t val) {
  cpu->X = val;
  cpu->Flags = (cpu->Flags & 0x7C) | (val & 0x80) | ((val == 0) << 1);
  return;
}

void LDY(CPU6502 *cpu, uint8_t val) {
  cpu->Y = val;
  cpu->Flags = (cpu->Flags & 0x7C) | (val & 0x80) | ((val == 0) << 1);
  return;
}

void LSR(CPU6502 *cpu) {
  uint8_t carry = cpu->ACC & 0x01;
  uint8_t val = (cpu->ACC >> 1);
  // N,Z,C
  cpu->Flags = (cpu->Flags & 0x7C) | (val & 0x80) | ((val == 0) << 1) | (carry);
  return;
}

void NOP() { return; }

void PHA(CPU6502 *cpu) {
  write(0x0100 + cpu->SP, cpu->ACC);
  cpu->SP--;
  cpu->Flags = (cpu->Flags & 0x7C) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void PHP(CPU6502 *cpu) {
  write(0x0100 + cpu->SP, cpu->Flags);
  cpu->SP--;
  return;
}

void PLA(CPU6502 *cpu) {
  cpu->SP++;
  uint8_t val = read(0x0100 + cpu->SP);
  cpu->ACC = val;
  return;
}

void PLP(CPU6502 *cpu) {
  cpu->SP++;
  uint8_t val = read(0x0100 + cpu->SP);
  cpu->Flags = val;
  return;
}

void ROL(CPU6502 *cpu) {
  uint8_t c_out = cpu->ACC & 0x80;
  uint8_t c_in = cpu->Flags & 0x01;
  cpu->ACC = (cpu->ACC << 1) | c_in;
  cpu->Flags = (cpu->Flags & 0x7C) | (cpu->ACC & 0x80) |
               ((cpu->ACC == 0) << 1) | (c_out >> 7);

  return;
}

void ROR(CPU6502 *cpu) {
  uint8_t c_in = cpu->ACC & 0x80;
  uint8_t c_out = cpu->Flags & 0x01;
  cpu->ACC = (cpu->ACC >> 1) | c_in;
  cpu->Flags = (cpu->Flags & 0x7C) | (cpu->ACC & 0x80) |
               ((cpu->ACC == 0) << 1) | (c_out >> 7);
}

void RTS(CPU6502 *cpu) {
  cpu->SP++;
  uint8_t lo = read(0x0100 + cpu->SP);
  cpu->SP++;
  uint8_t hi = read(0x0100 + cpu->SP);

  cpu->PC = (hi << 8) | lo;
  return;
}

void RTI(CPU6502 *cpu) {
  cpu->SP++;
  cpu->Flags = read(0x0100 + cpu->SP);
  cpu->SP++;
  uint8_t lo = read(0x0100 + cpu->SP);
  cpu->SP++;
  uint8_t hi = read(0x0100 + cpu->SP);

  cpu->PC = (hi << 8) | lo;
  return;
}

void SEC(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags | 0x01;
  return;
}
void SED(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags | 0x08;
  return;
}

void SEI(CPU6502 *cpu) {
  cpu->Flags = cpu->Flags | 0x04;
  return;
}

void STA(CPU6502 *cpu, uint16_t addr) {
  write(addr, cpu->ACC);
  return;
}

void STX(CPU6502 *cpu, uint16_t addr) {
  write(addr, cpu->X);
  return;
}

void STY(CPU6502 *cpu, uint16_t addr) {
  write(addr, cpu->Y);
  return;
}

void TAX(CPU6502 *cpu) {
  cpu->X = cpu->ACC;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->X & 0x80) | ((cpu->X == 0) << 1);
  return;
}

void TXA(CPU6502 *cpu) {
  cpu->ACC = cpu->X;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void TSX(CPU6502 *cpu) {
  cpu->X = cpu->SP;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->X & 0x80) | ((cpu->X == 0) << 1);
  return;
}

void TXS(CPU6502 *cpu) {
  cpu->SP = cpu->X;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->SP & 0x80) | ((cpu->SP == 0) << 1);
  return;
}

void TAY(CPU6502 *cpu) {
  cpu->Y = cpu->ACC;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->Y & 0x80) | ((cpu->Y == 0) << 1);
  return;
}

void TYA(CPU6502 *cpu) {
  cpu->ACC = cpu->Y;
  cpu->Flags = (cpu->Flags & 0x7D) | (cpu->ACC & 0x80) | ((cpu->ACC == 0) << 1);
  return;
}

void SBC(CPU6502 *cpu, uint8_t val) {
  ADC(cpu, ~val);
  return;
}
