#ifndef RENDERER_H
#define RENDERER_H

#include "SDL_render.h"
#include "vector2.h"
#include <map.h>
#include <world.h>
#include <graph.h>

struct Renderer {
  SDL_Renderer *renderer;
  int sw, sh;
};

struct EnemyRenderData {
  double dist;
  int x1;
  int x2;
};


struct Renderer init_renderer(int sw, int sh, SDL_Renderer *sdl_renderer);

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid);

void draw_matrix(struct Renderer *_renderer, struct Graph *graph);

void draw_number(struct Renderer *_renderer, int number, int row);

void draw_darkness(struct Renderer *_renderer);

void draw_victory(struct Renderer *_renderer);

void draw_death(struct Renderer *_renderer);

void draw_walls(struct Renderer *_renderer, struct Player player, struct Enemy enemy, struct World *world);

struct EnemyRenderData get_enemy_render_data(struct Player player, struct Enemy enemy);

SDL_Surface *parse_image();

#endif
