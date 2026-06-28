#ifndef CPU_H

#define CPU_H
#include <stdint.h>
typedef struct {
  uint8_t ACC;   // Accumulator
  uint8_t X;     // Index register X
  uint8_t Y;     // Index register Y
  uint8_t SP;    // Stack Pointer (points into $0100-$01FF)
  uint16_t PC;   // Program Counter
  uint8_t Flags; // flags defined below wht are the flags
} CPU6502;
uint8_t fetch(CPU6502 *cpu);
void execute(CPU6502 *cpu, uint8_t idx);
void init(CPU6502 *cpu);
// NV1B DIZC
// |||| ||||
// |||| |||+- Carry
// |||| ||+-- Zero
// |||| |+--- Interrupt Disable
// |||| +---- Decimal
// |||+------ (No CPU effect; see: the B flag)
// ||+------- (No CPU effect; always pushed as 1)
// |+-------- Overflow
// +--------- Negative

#endif
