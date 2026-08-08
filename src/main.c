#include <SDL2/SDL_surface.h>
#include <main.h>
#include <string.h>
#include <world.h>
#include "SDL_mouse.h"
#include <player.h>
#include <enemy.h>
#include "SDL_timer.h"
#include "SDL_video.h"
#include "renderer.h"
#include "vector2.h"
#include <SDL.h>
#include <SDL_rect.h>
#include <SDL_render.h>
#include <math.h>
#include <stdio.h>
#include <map.h>
#include <raycaster.h>
#include <graph.h>
#include <stdlib.h>
#include <time.h>

int loop();

int sw, sh;
struct Graph graph;
int matrix_timer;
int ufo_timer;
int start_time, end_time, delta_time, curr_time, timestamp;
int v1, v2;
int exit_timer;

int main(int argc, char *argv[]) {
  //srand(228);
  //srand(2026);
  srand(time(NULL));
  const char *difficulty = "normal";
  //srand(495);
  if (argc == 2) {
    difficulty = argv[1];
    printf("%s\n", difficulty);
  }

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
  matrix_timer = 300;
  exit_timer = 100;
  state = STATE_MATRIX;
  int verticies = 12;
  if (strcmp(difficulty, "easy") == 0) {
    verticies = 8;
  }
  else if (strcmp(difficulty, "normal") == 0) {
    verticies = 12;
  }
  else if (strcmp(difficulty, "hard") == 0) {
    verticies = 16;
  }
  else if (strcmp(difficulty, "lunatic") == 0) {
    verticies = 20;
  }
  graph = init_graph(verticies);
  world = generate_world(&graph);
  world.player = Player_init();
  int max = max_dist_verticies(&graph, &v1, &v2);
  printf("max = %d\n", max);
  printf("v1 = %d\n", v1);
  printf("v2 = %d\n", v2);
  int *parent = malloc(sizeof(int) * graph.n);
  dijkstra(&graph, v1, NULL, parent);
  int v2c = v2;
  int rooms = 0;
  while (parent[v2c] != v1) {
    v2c = parent[v2c];
    rooms++;
    printf("%d ", v2c);
  }
  printf("\n");
  ufo_timer = (rooms + max) / 2;
  world.player.mapid = v1;
  sw = displayMode.w;
  sh = displayMode.h;
  renderer = init_renderer(sw, sh, sdl_renderer);
  struct Vector2 e_pos = {.x = 8, .y = 8};
  world.enemy.position = e_pos;
  world.enemy.mapid = v1;
  SDL_ShowCursor(SDL_DISABLE);
  SDL_SetRelativeMouseMode(SDL_TRUE);
  int tick = 0;
  start_time = SDL_GetTicks64();
  timestamp = 0;
  while (loop()) {
    tick++;
    SDL_Delay(20);
    if (state == STATE_VICTORY || state == STATE_DEATH) {
      if (exit_timer == 0) {
        if (state == STATE_VICTORY) {
          return 1;
        }
        else {
          return 0;
        }
      }
      else {
        exit_timer--;
      }
    }
  }
  return 0;
}

int loop() {
  curr_time = SDL_GetTicks64();
  delta_time = curr_time - start_time;
  if (delta_time > timestamp) {
    timestamp += 1000;
    matrix_timer--;
    if (state == STATE_GAME) {
      if (ufo_timer > 0) ufo_timer--;
    }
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
    case STATE_MATRIX: {
      draw_matrix(&renderer, &graph);
      draw_number(&renderer, matrix_timer, 1);
      draw_number(&renderer, v1, 2);
      draw_number(&renderer, v2, 3);
      if (matrix_timer == 0) {
        state = STATE_GAME;
      }
      if (keys[SDL_SCANCODE_SPACE]) {
        state = STATE_GAME;
      }
      break;
    }
    case STATE_GAME: {
      draw_number(&renderer, ufo_timer, 1);
      draw_number(&renderer, world.player.mapid, 2);
      draw_number(&renderer, v2, 3);
      if (ufo_timer == 0) {
        struct Vector2 v = world.enemy.position;
        Vector2_multiply_by_value(&v, -1);
        Vector2_add(&v, &world.player.position);
        if (Vector2_length(&v) < 0.5 && world.player.mapid == world.enemy.mapid) {
          state = STATE_DEATH;
        }
        Enemy_update(&world, &graph);
      }
      if (world.player.mapid == v2) {
        state = STATE_VICTORY;
      }
      Player_update(&world, keys, mdx);
      SDL_SetRenderDrawColor(sdl_renderer, 100, 100, 100, 255);
      draw_walls(&renderer, world.player, world.enemy, &world);
      draw_grid(&renderer, &world, world.player.mapid);
      break;
    }
    case STATE_DEATH: {
      draw_death(&renderer);
      break;
    }
    case STATE_VICTORY: {
      draw_victory(&renderer);
      break;
    }
  }
  SDL_RenderPresent(sdl_renderer);
  return 1;
}
