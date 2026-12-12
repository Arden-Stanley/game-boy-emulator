#ifndef DESKTOP_WINDOW_H
#define DESKTOP_WINDOW_H
#include <SDL2/SDL.h>

typedef struct Window {
  uint32_t width, height;
  char *title;
  SDL_Window *window_handle;
  SDL_Renderer *renderer_handle;
} Window;

void window_init(Window *window);

void window_update(Window *window);

void window_destroy(Window *window);

#endif
