#ifndef DECODE_H
#define DECODE_H

#include "cpu.h"
#include <stdint.h>

void execute(CPU6502 *cpu, uint8_t opcode);

#endif
