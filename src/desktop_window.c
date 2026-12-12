#include "desktop_window.h"

void window_init(Window *window) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO) < 0) {
    printf("ERROR: FAILURE INITIALIZING SDL\n");
  };
  window->window_handle =
      SDL_CreateWindow(window->title, 0, 0, window->width, window->height, 0);
  if (!window->window_handle) {
    printf("ERROR: FAILURE TO OPEN WINDOW\n");
  }
  window->renderer_handle = SDL_CreateRenderer(window->window_handle, -1, 0);
  if (!window->renderer_handle) {
    printf("ERROR: FAILURE CREATING RENDERER\n");
  }
}

void window_update(Window *window) {
  SDL_SetRenderDrawColor(window->renderer_handle, 129, 12, 100, 255);
  SDL_RenderClear(window->renderer_handle);
  SDL_RenderPresent(window->renderer_handle);
}

void window_destroy(Window *window) {
  SDL_DestroyWindow(window->window_handle);
  SDL_DestroyRenderer(window->renderer_handle);
  SDL_Quit();
}
