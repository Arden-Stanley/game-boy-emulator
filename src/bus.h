#ifndef BUS_H
#define BUS_H

#include "timer.h"
#include <stdint.h>

#define MEM_DIV 0xFF04
#define MEM_TIMA 0xFF05
#define MEM_TMA 0xFF06
#define MEM_TAC 0xFF07
#define MEM_IF 0xFF0F
#define MEM_IE 0xFFFF

typedef struct {
  uint8_t *rom;
  uint32_t rom_size;
  uint8_t *ext_ram;
  uint32_t ext_ram_size;

  uint8_t vram[0x2000];
  uint8_t wram[0x2000];
  uint8_t oam[0x0A0];
  uint8_t io[0x080];
  uint8_t hram[0x07F];
  uint8_t ie;

  Timer *timer;
} Bus;

void bus_init(Bus *bus, Timer *timer);

uint8_t bus_read8(Bus *bus, uint16_t addr);
void bus_write(Bus *bus, uint16_t addr, uint8_t data);

void bus_load_rom(Bus *bus, const char *path);
void bus_cleanup(Bus *bus);

#endif
