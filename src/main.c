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
#include <SDL2/SDL_ttf.h>
#include <data.h>

int loop();

int sw, sh;
int delta_time, curr_time;
double dt;
bool t_pressed;
int terminal_index;

int main(int argc, char *argv[]) {
  //srand(228);
  //srand(2026);
  srand(time(NULL));
  t_pressed = false;
  //srand(495);

  if (SDL_Init(SDL_INIT_EVERYTHING) < 0) {
    printf("Error initializing SDL: %s\n", SDL_GetError());
    return -1;
  }
  if (TTF_Init() == -1) {
    printf("TTF init error: %s\n", TTF_GetError());
    return -1;
  }
  SDL_GetDesktopDisplayMode(0, &displayMode);
  int result = SDL_CreateWindowAndRenderer(
      displayMode.w, displayMode.h, SDL_WINDOW_FULLSCREEN, &window, &sdl_renderer);
  if (result != 0) {
    printf("Failed to create window and renderer: %s\n", SDL_GetError());
  }
  import_world(&world);
  readTerminals(&world);
  readOutputs(&world);
  init_uiconfig();
  world.player = Player_init();
  state = STATE_GAME;
  sw = displayMode.w;
  sh = displayMode.h;
  renderer = init_renderer(sw, sh, sdl_renderer);
  init_terminals(&renderer, &world);
  init_digits(&renderer, &digits);
  SDL_ShowCursor(SDL_DISABLE);
  SDL_SetRelativeMouseMode(SDL_TRUE);
  int tick = 0;
  curr_time = SDL_GetTicks64();
  while (loop()) {
    tick++;
    SDL_Delay(20);
  }
  return 0;
}

int loop() {
  delta_time = SDL_GetTicks64() - curr_time;
  curr_time = SDL_GetTicks64();
  dt = (double)delta_time / 20.f;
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
      World_update(&world);
      bool is_killed = update_bullets(&world);
      if (is_killed) return 0;
      SDL_SetRenderDrawColor(sdl_renderer, 100, 100, 100, 255);
      struct BlockHit blockHit = draw_walls(&renderer, &world);
      if (blockHit.length < 3 && blockHit.block.type == BT_TERMINAL && keys[SDL_SCANCODE_T] && t_pressed == false) {
        t_pressed = true;
        terminal_index = blockHit.block.index;
      }
      if (!keys[SDL_SCANCODE_T] && t_pressed) {
        t_pressed = false;
        state = STATE_TERMINAL;
      }
      //draw_grid(&renderer, &world, world.player.mapid);
      draw_health(&renderer, &digits, world.player);
      break;
    }
    case STATE_TERMINAL: {
      draw_terminal(&renderer, &world, terminal_index);
      if (keys[SDL_SCANCODE_T] && t_pressed == false) {
        t_pressed = true;
      }
      if (!keys[SDL_SCANCODE_T] && t_pressed) {
        t_pressed = false;
        state = STATE_GAME;
      }
      break;
    }
  }
  SDL_RenderPresent(sdl_renderer);
  return 1;
}
