#ifndef INSTRUCTIONS_H
#define INSTRUCTIONS_H

#include "cpu.h"
#include <stdint.h>

void ADC(CPU6502 *cpu, uint8_t val);
void AND(CPU6502 *cpu, uint8_t val);
void ASL(CPU6502 *cpu);
void BCC(CPU6502 *cpu, uint8_t val);
void BCS(CPU6502 *cpu, uint8_t val);
void BEQ(CPU6502 *cpu, uint8_t val);
void BNE(CPU6502 *cpu, uint8_t val);
void BMI(CPU6502 *cpu, uint8_t val);
void BPL(CPU6502 *cpu, uint8_t val);
void BIT(CPU6502 *cpu, uint8_t val);
void BRK(CPU6502 *cpu);
void BVC(CPU6502 *cpu, uint8_t val);
void BVS(CPU6502 *cpu, uint8_t val);
void CLC(CPU6502 *cpu);
void CLD(CPU6502 *cpu);
void CLI(CPU6502 *cpu);
void CLV(CPU6502 *cpu);
void CMP(CPU6502 *cpu, uint8_t val);
void CPX(CPU6502 *cpu, uint8_t val);
void CPY(CPU6502 *cpu, uint8_t val);
void DEC(CPU6502 *cpu, uint16_t addr);
void INC(CPU6502 *cpu, uint16_t addr);
void DEX(CPU6502 *cpu);
void INX(CPU6502 *cpu);
void DEY(CPU6502 *cpu);
void INY(CPU6502 *cpu);
void EOR(CPU6502 *cpu, uint8_t val);
void ORA(CPU6502 *cpu, uint8_t val);
void JMP(CPU6502 *cpu, uint16_t val);
void JSR(CPU6502 *cpu, uint16_t val);
void LDA(CPU6502 *cpu, uint8_t val);
void LDX(CPU6502 *cpu, uint8_t val);
void LDY(CPU6502 *cpu, uint8_t val);
void LSR(CPU6502 *cpu);
void NOP();
void PHA(CPU6502 *cpu);
void PHP(CPU6502 *cpu);
void PLA(CPU6502 *cpu);
void PLP(CPU6502 *cpu);
void ROL(CPU6502 *cpu);
void ROR(CPU6502 *cpu);
void RTS(CPU6502 *cpu);
void RTI(CPU6502 *cpu);
void SEC(CPU6502 *cpu);
void SED(CPU6502 *cpu);
void SEI(CPU6502 *cpu);
void STA(CPU6502 *cpu, uint16_t addr);
void STX(CPU6502 *cpu, uint16_t addr);
void STY(CPU6502 *cpu, uint16_t addr);
void TAX(CPU6502 *cpu);
void TXA(CPU6502 *cpu);
void TSX(CPU6502 *cpu);
void TXS(CPU6502 *cpu);
void TAY(CPU6502 *cpu);
void TYA(CPU6502 *cpu);
void SBC(CPU6502 *cpu, uint8_t val);

#endif
