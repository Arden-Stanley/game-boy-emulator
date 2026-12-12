#include "desktop_events.h"

void event_poll() { SDL_PollEvent(&event); }

bool event_is_closing() {
  if (event.type == SDL_QUIT) {
    return true;
  }
  return false;
}
