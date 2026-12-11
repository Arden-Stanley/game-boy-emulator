#include "itrpt.h"

uint8_t op_di(CPU *cpu) {
  cpu->ime = 0;
  cpu->enable_intrpt = 0;
  return 1;
}

uint8_t op_ei(CPU *cpu) {
  cpu->enable_intrpt = 1;
  return 1;
}

uint8_t op_halt(CPU *cpu, Bus *bus) {
  // printf("HALT INSTRUCTION ENCOUNTERED\n");
  if (cpu->ime) {
    cpu->halted = 1;
    // printf("CPU HALTED\n");
  } else if ((bus_read8(bus, MEM_IF) & bus_read8(bus, MEM_IE)) != 0) {
    cpu->halt_bug = 1;
    // printf("HALT BUG INITIATED\n");
  } else {
    cpu->halted = 1;
    // printf("CPU HALTED\n");
  }
  return 1;
}
