#ifndef RENDERER_H
#define RENDERER_H

#include "SDL_render.h"
#include "vector2.h"
#include <world.h>

struct Renderer {
  SDL_Renderer *renderer;
  int sw, sh;
  int rw, rh;
  int real_rw, real_rh;
  double sizeMult;
  int dx;
  int bullets_render_data[50][360];
};

struct EnemyRenderData {
  double dist;
  int x1;
  int x2;
};

struct Digits {
  SDL_Texture *red_digits;
  SDL_Texture *yellow_digits;
};

struct HealthUiConfig {
  int rectX;
  int rectY;
  int width;
  int height;
  int fontSize;
};

struct BlockHit {
  struct Block block;
  double length;
};

struct UiConfig {
  struct HealthUiConfig healthUiConfig;
};

struct TerminalTextures {
  SDL_Texture *textures[50][20];
};


void init_uiconfig();

void draw_terminal(struct Renderer *_renderer, struct World *world, int terminal_index);

void init_terminals(struct Renderer *_renderer, struct World *world);

void init_digits(struct Renderer *_renderer, struct Digits *digits);

struct Renderer init_renderer(int sw, int sh, SDL_Renderer *sdl_renderer);

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid);

void draw_number(struct Renderer *_renderer, int number, int row);

struct BlockHit draw_walls(struct Renderer *_renderer, struct World *world);

struct EnemyRenderData get_enemy_render_data(struct Player player, struct Bullet *bullet);

double get_enemy_render_data_2(struct Player player, struct Bullet *bullet, int objects[360]);

SDL_Surface *parse_image(const char *path, int w, int h);

void draw_health(struct Renderer *_renderer, struct Digits *digits, struct Player player);

#endif
