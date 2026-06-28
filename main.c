#include "cpu.h"
#include "memory.h"
#include <stdint.h>
int main() {

  CPU6502 my_cpu;
  init(&my_cpu);
  if (load_bin_to_ram("data.bin", ram, sizeof(ram)) != 0) {
    return 0;
  }
  while (1) {
    uint8_t opcode = fetch(&my_cpu);
    execute(&my_cpu, opcode);
  }
}
