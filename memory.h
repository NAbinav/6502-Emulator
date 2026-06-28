#ifndef MEMORY_H
#define MEMORY_H

#include <stddef.h>
#include <stdint.h>
extern uint8_t ram[0x0800];
uint8_t read(uint16_t addr);
void write(uint16_t addr, uint8_t val);
int load_bin_to_ram(const char *filename, uint8_t *ram, size_t size);
#endif
