#ifndef MAIN_H
#define MAIN_H

#include "SDL.h"
#include <renderer.h>
#include <world.h>

SDL_Window *window;
SDL_Renderer *sdl_renderer;
struct Renderer renderer;
SDL_DisplayMode displayMode;
struct World world;
enum State state;

enum State {
  STATE_MATRIX,
  STATE_GAME,
  STATE_VICTORY,
  STATE_DEATH
};

int main(int argc, char *argv[]);

#endif
