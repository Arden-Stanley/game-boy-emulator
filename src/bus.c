#include "bus.h"
#include "timer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void bus_init(Bus *bus, Timer *timer) {
  memset(bus, 0, sizeof(Bus));
  bus->timer = timer;
}

uint8_t bus_read8(Bus *bus, uint16_t addr) {
  if (addr < 0x8000) {
    return bus->rom[addr];
  } else if (addr < 0xA000) {
    return bus->vram[addr - 0x8000];
  } else if (addr < 0xC000) {
    return bus->ext_ram[addr - 0xA000];
  } else if (addr < 0xE000) {
    return bus->wram[addr - 0xC000];
  } else if (addr < 0xFE00) {
    return bus->wram[addr - 0xE000];
  } else if (addr < 0xFEA0) {
    return bus->oam[addr - 0xFE00];
  } else if (addr < 0xFF00) {
    return 0x00;
  } else if (addr < 0xFF80) {
    return bus->io[addr - 0xFF00];
  } else if (addr < 0xFFFF) {
    return bus->hram[addr - 0xFF80];
  } else if (addr == 0xFFFF) {
    return bus->ie;
  }
  return 0x00;
}

void bus_write(Bus *bus, uint16_t addr, uint8_t data) {
  if (addr == 0xFF02 && data == 0x81) {
    char c = 0x7F & bus_read8(bus, 0xFF01);
    printf("%c", c);
    bus_write(bus, 0xFF02, 0x00);
  }

  if (addr < 0x8000) {
    bus->rom[addr] = data;
  } else if (addr < 0xA000) {
    bus->vram[addr - 0x8000] = data;
  } else if (addr < 0xC000) {
    bus->ext_ram[addr - 0xA000] = data;
  } else if (addr < 0xE000) {
    bus->wram[addr - 0xC000] = data;
  } else if (addr < 0xFE00) {
    bus->wram[addr - 0x2000] = data;
  } else if (addr < 0xFEA0) {
    bus->oam[addr - 0xFE00] = data;
  } else if (addr < 0xFF00) {
  } else if (addr < 0xFF80) {
    switch (addr) {
    case MEM_DIV:
      bus->timer->div = 0x00;
      break;
    case MEM_TIMA:
      bus->timer->tima = data;
      break;
    case MEM_TMA:
      bus->timer->tma = data;
      break;
    case MEM_TAC:
      bus->timer->tac = data;
      break;
    default:
      break;
    }
    bus->io[addr - 0xFF00] = data;
  } else if (addr < 0xFFFF) {
    bus->hram[addr - 0xFF80] = data;
  } else if (addr == MEM_IE) {
    bus->ie = data;
  } else {
    printf("Memory Address Out of Bounds: %04X", addr);
  }
}

void bus_load_rom(Bus *bus, const char *path) {
  FILE *file = fopen(path, "rb");
  if (file == NULL) {
    printf("No file exists: %s", path);
    return;
  }
  fseek(file, 0, SEEK_END);

  long size = ftell(file);
  char temp;
  rewind(file);

  printf("Rom Size: %i\n\n", (int)size);
  bus->rom = malloc(size * sizeof(uint8_t));
  bus->ext_ram = malloc(0x1FFF * sizeof(uint8_t));
  fread(bus->rom, sizeof(uint8_t), size, file);

  fclose(file);
}

void bus_cleanup(Bus *bus) {
  free(bus->rom);
  free(bus->ext_ram);
}
