#ifndef DESKTOP_EVENTS_H
#define DESKTOP_EVENTS_H
#include <SDL2/SDL.h>
#include <stdbool.h>

typedef enum EVENT_TYPE { QUIT = 0 } EVENT_TYPE;

static SDL_Event event;

void event_poll();

bool event_is_closing();

#endif
