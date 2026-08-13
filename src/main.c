#include <SDL2/SDL_surface.h>
#include <main.h>
#include <string.h>
#include <world.h>
#include "SDL_mouse.h"
#include <player.h>
#include <enemy.h>
#include "SDL_timer.h"
#include "SDL_video.h"
#include "bullet.h"
#include "renderer.h"
#include "vector2.h"
#include <SDL.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <math.h>
#include <stdio.h>
#include <raycaster.h>
#include <stdlib.h>
#include <time.h>

int loop();

int sw, sh;
int start_time, end_time, delta_time, curr_time, timestamp;

int main(int argc, char *argv[]) {
  //srand(228);
  //srand(2026);
  srand(time(NULL));
  //srand(495);

  if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
    printf("Error initializing SDL: %s\n", SDL_GetError());
    return -1;
  }
  SDL_GetDesktopDisplayMode(0, &displayMode);
  int result = SDL_CreateWindowAndRenderer(
      displayMode.w, displayMode.h, SDL_WINDOW_FULLSCREEN, &window, &sdl_renderer);
  if (result != 0) {
    printf("Failed to create window and renderer: %s\n", SDL_GetError());
  }
  import_world(&world);
  world.player = Player_init();
  state = STATE_GAME;
  sw = displayMode.w;
  sh = displayMode.h;
  renderer = init_renderer(sw, sh, sdl_renderer);
  SDL_ShowCursor(SDL_DISABLE);
  SDL_SetRelativeMouseMode(SDL_TRUE);
  int tick = 0;
  start_time = SDL_GetTicks64();
  timestamp = 0;
  while (loop()) {
    tick++;
    SDL_Delay(20);
  }
  return 0;
}

int loop() {
  curr_time = SDL_GetTicks64();
  delta_time = curr_time - start_time;
  if (delta_time > timestamp) {
    timestamp += 1000;
  }
  //SDL_WarpMouseInWindow(WIN, 50, 50);
  const unsigned char *keys = SDL_GetKeyboardState(NULL);

  SDL_Event e;
  SDL_Rect r;
  int mdx = 0;

  SDL_SetRenderDrawColor(sdl_renderer, 100, 100, 100, 255);
  SDL_RenderClear(sdl_renderer);

  SDL_WarpMouseGlobal(sw / 2, sh / 2);
  while (SDL_PollEvent(&e) != 0) {
    switch (e.type) {
    case SDL_QUIT:
      return 0;
    case SDL_MOUSEMOTION:
#ifdef WINDOWS
      mdx = e.motion.xrel;
#else 
      mdx = -e.motion.xrel;
#endif
    }
  }
  switch (state) {
    case STATE_GAME: {
      Player_update(&world, keys, mdx);
      bool is_killed = update_bullets(&world);
      if (is_killed) return 0;
      SDL_SetRenderDrawColor(sdl_renderer, 100, 100, 100, 255);
      draw_walls(&renderer, &world);
      draw_grid(&renderer, &world, world.player.mapid);
      break;
    }
  }
  SDL_RenderPresent(sdl_renderer);
  return 1;
}
