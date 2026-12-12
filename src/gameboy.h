#ifndef GAMEBOY_H
#define GAMEBOY_H
#include "bus.h"
#include "cpu.h"
#include "desktop_events.h"
#include "desktop_window.h"
#include "timer.h"
#include <stdbool.h>
#include <stdlib.h>

typedef struct GameBoy {
  Bus bus;
  CPU cpu;
  Timer timer;
  Window window;
} GameBoy;

GameBoy *gameboy_create();
void gameboy_run(GameBoy *gb);
void gameboy_destroy(GameBoy *gb);

#endif
