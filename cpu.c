#include "cpu.h"
#include "memory.h"
#include <stdint.h>

CPU6502 *cpu;

uint8_t fetch(CPU6502 *cpu) {
  uint8_t opcode = read(cpu->PC++);
  return opcode;
}

void init(CPU6502 *cpu) {
  uint8_t lo = read(0xFFFC);
  uint8_t hi = read(0xFFFD);
  cpu->PC = (hi << 8) | lo;
  cpu->SP = 0xFD;
  cpu->Flags = 0x24;
  return;
}
