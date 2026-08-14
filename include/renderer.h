#ifndef RENDERER_H
#define RENDERER_H

#include "SDL_render.h"
#include "vector2.h"
#include <world.h>

struct Renderer {
  SDL_Renderer *renderer;
  int sw, sh;
  int bullets_render_data[50][360];
};

struct EnemyRenderData {
  double dist;
  int x1;
  int x2;
};


struct Renderer init_renderer(int sw, int sh, SDL_Renderer *sdl_renderer);

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid);

void draw_number(struct Renderer *_renderer, int number, int row);

void draw_walls(struct Renderer *_renderer, struct World *world);

struct EnemyRenderData get_enemy_render_data(struct Player player, struct Bullet *bullet);

double get_enemy_render_data_2(struct Player player, struct Bullet *bullet, int objects[360]);

SDL_Surface *parse_image(const char *path, int w, int h);

#endif
