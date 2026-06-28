#include "memory.h"
#include <stdint.h>
#include <stdio.h>

uint8_t ram[0x0800];

int load_bin_to_ram(const char *filename, uint8_t *ram, size_t size) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    perror("Error opening file");
    return -1;
  }
  size_t bytes_read = fread(ram, 1, size, file);
  (void)bytes_read;
  fclose(file);
  return 0;
}

uint8_t read(uint16_t addr) {
  addr = addr & 0x07FF;
  return ram[addr];
}
void write(uint16_t addr, uint8_t val) {
  addr = addr & 0x07FF;
  ram[addr] = val;
  return;
}
