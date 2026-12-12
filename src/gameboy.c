#include "gameboy.h"
#include "interrupt.h"

GameBoy *gameboy_create() {
  GameBoy *gb = malloc(sizeof(GameBoy));
  timer_init(&gb->timer);
  cpu_init(&gb->cpu);
  bus_init(&gb->bus, &gb->timer);
  gb->window = (Window){.width = 1280, .height = 720, .title = "test"};
  window_init(&gb->window);
  return gb;
}

void gameboy_run(GameBoy *gb) {

  while (gb->cpu.running && !event_is_closing()) {
    gb->timer.cycle_count += cpu_step(&gb->cpu, &gb->bus);
    timer_increment(&gb->timer);
    if (gb->timer.request_interrupt)
      interrupt_set_req(&gb->bus, IRQ_TIMER, true);
    window_update(&gb->window);
    event_poll();
  }
}

void gameboy_destroy(GameBoy *gb) {
  bus_cleanup(&gb->bus);
  window_destroy(&gb->window);
  free(gb);
  gb = NULL;
}
