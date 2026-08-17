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

struct UiConfig {
  struct HealthUiConfig healthUiConfig;
};


void init_uiconfig();

void draw_terminal(struct Renderer *_renderer, struct World *world, int terminal_index);

void init_terminals(struct Renderer *_renderer, struct World *world);

void init_digits(struct Renderer *_renderer, struct Digits *digits);

struct Renderer init_renderer(int sw, int sh, SDL_Renderer *sdl_renderer);

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid);

void draw_number(struct Renderer *_renderer, int number, int row);

struct Block draw_walls(struct Renderer *_renderer, struct World *world);

struct EnemyRenderData get_enemy_render_data(struct Player player, struct Bullet *bullet);

double get_enemy_render_data_2(struct Player player, struct Bullet *bullet, int objects[360]);

SDL_Surface *parse_image(const char *path, int w, int h);

void draw_health(struct Renderer *_renderer, struct Digits *digits, struct Player player);

#endif
