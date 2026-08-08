#include "SDL_pixels.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_timer.h"
#include "map.h"
#include "vector2.h"
#include <math.h>
#include <renderer.h>
#include <raycaster.h>
#include <stdio.h>
#include <stdlib.h>

SDL_Texture *wall;
SDL_Texture *portals;
SDL_Texture *enemy_texture;
SDL_Texture *digits_texture;
SDL_Texture *death_texture;
SDL_Texture *victory_texture;

SDL_Surface *parse_image() {
  SDL_Surface *temp = SDL_LoadBMP("ufo.bmp");
  SDL_Surface *enemy_surface = SDL_CreateRGBSurfaceWithFormat(0, 128, 128, 32, SDL_PIXELFORMAT_RGBA8888);
  for (int y = 0; y < 128; y++) {
    for (int x = 0; x < 128; x++) {
      Uint32 pixel_value = *(Uint32 *)((Uint8 *)temp->pixels + y * temp->pitch + x * 3);
      Uint32 *target_pixel = (Uint32 *)((Uint8 *)enemy_surface->pixels + y * enemy_surface->pitch + x * 4);
      Uint8 r, g, b;
      SDL_GetRGB(pixel_value, temp->format, &r, &g, &b);
      Uint32 result;
      if (r == 255 && g == 0 && b == 255) {
        result = SDL_MapRGBA(enemy_surface->format, 0, 0, 0, 0);
      }
      else {
        result = SDL_MapRGBA(enemy_surface->format, r, g, b, 255);
      }
      *target_pixel = result;
    }
  }
  return enemy_surface;
}

struct Renderer init_renderer(int sw, int sh, SDL_Renderer *sdl_renderer) {
  struct Renderer renderer = {
    .sw = sw,
    .sh = sh,
    .renderer = sdl_renderer
  };
  SDL_Surface *surface = SDL_LoadBMP("test2.bmp");
  wall = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_Surface *surface2 = SDL_LoadBMP("portals.bmp");
  portals = SDL_CreateTextureFromSurface(sdl_renderer, surface2);
  SDL_Surface *digits_surface = SDL_LoadBMP("digits2.bmp");
  digits_texture = SDL_CreateTextureFromSurface(sdl_renderer, digits_surface);
  SDL_Surface *death_surface = SDL_LoadBMP("death.bmp");
  death_texture = SDL_CreateTextureFromSurface(sdl_renderer, death_surface);
  SDL_Surface *victory_surface = SDL_LoadBMP("victory.bmp");
  victory_texture = SDL_CreateTextureFromSurface(sdl_renderer, victory_surface);
  enemy_texture = SDL_CreateTextureFromSurface(sdl_renderer, parse_image());
  return renderer;
}

void draw_matrix(struct Renderer *_renderer, struct Graph *graph) {
  SDL_Renderer *renderer = _renderer->renderer;
  int n = graph->n;
  int sw = _renderer->sw;
  int sh = _renderer->sh;
  int mw = n * 32;
  int mh = n * 32;
  int ix = (sw - mw) / 2;
  int iy = (sh - mh) / 2;
  for (int y = 0; y < n; y++) {
    for (int x = 0; x < n; x++) {
      int v = graph->weights[y][x];
      SDL_Rect src = {
        .x = v * 32,
        .y = 0,
        .w = 32,
        .h = 32
      };
      SDL_Rect dst = {
        .x = ix + x * 32,
        .y = iy + y * 32,
        .w = 32,
        .h = 32
      };
      SDL_RenderCopy(renderer, digits_texture, &src, &dst);
    }
  }
}

void draw_number(struct Renderer *_renderer, int time, int row) {
  int nums[5];
  int k = 0;
  SDL_Renderer *renderer = _renderer->renderer;
  int sw = _renderer->sw;
  int sh = _renderer->sh;
  int ix = sw / 2;
  int iy = 32 * row;
  for (int i = 0; i < 5; i++) {
    nums[i] = -1;
  }
  while (time > 9) {
    nums[k] = time % 10;
    time /= 10;
    k++;
  }
  nums[k] = time;
  k++;
  for (int i = 0; i < k; i++) {
    SDL_Rect src = {
      .x = nums[i] * 32,
      .y = 0,
      .w = 32,
      .h = 32
    };
    SDL_Rect dst = {
      .x = ix + (k - i - 1) * 32,
      .y = iy,
      .w = 32,
      .h = 32
    };
    SDL_RenderCopy(renderer, digits_texture, &src, &dst);
  }
}

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid) {
  SDL_Renderer *renderer = _renderer->renderer;
  SDL_SetRenderDrawColor(renderer, 0, 0, 128, 255);
  int length = 32;
  int csize = 8;
  for (int x = 0; x < length + 1; x++) {
    SDL_RenderDrawLineF(renderer, x * csize, 0, x * csize, length * csize);
  }
  for (int y = 0; y < length + 1; y++) {
    SDL_RenderDrawLineF(renderer, 0, y * csize, csize * length, y * csize);
  }
  for (int y = 0; y < length; y++) {
    for (int x = 0; x < length; x++) {
      if (world->maps[mapid].tiles[y][x] != 0) {
        SDL_Rect rect;
        rect.x = x * csize;
        rect.y = y * csize;
        rect.w = csize;
        rect.h = csize;
        SDL_RenderFillRect(renderer, &rect);
      }
    }
  }
}

void draw_victory(struct Renderer *_renderer) {
  SDL_Renderer *renderer = _renderer->renderer;
  SDL_Rect dst = {
    .x = 0,
    .y = 0,
    .w = 800,
    .h = 600
  };
  SDL_RenderCopy(renderer, victory_texture, NULL, &dst);
}

void draw_death(struct Renderer *_renderer) {
  SDL_Renderer *renderer = _renderer->renderer;
  SDL_Rect dst = {
    .x = 0,
    .y = 0,
    .w = 800,
    .h = 600
  };
  SDL_RenderCopy(renderer, death_texture, NULL, &dst);
}

struct EnemyRenderData get_enemy_render_data(struct Player player, struct Enemy enemy) {
  struct Vector2 enemy_in_player_system 
    = to_camera_coordinate_system(player.position, -player.dir, enemy.position);
  double y1 = enemy_in_player_system.y + 0.5;
  double y2 = enemy_in_player_system.y - 0.5;
  double x = enemy_in_player_system.x;
  // -1 < tg1 < 1 <=> 0 < screen.x < 360
  double tg1 = y1 / x;
  double tg2 = y2 / x;

  tg1 += 1;
  tg2 += 1;
  tg1 *= 180;
  tg2 *= 180;
  int x1 = (int) tg1;
  int x2 = (int) tg2;
  x1 = 360 - x1;
  x2 = 360 - x2;
  if (x < 0) {
    x1 = -1;
    x2 = -1;
  }
  struct EnemyRenderData enemyRenderData = {
    .dist = x,
    .x1 = x1,
    .x2 = x2,
  };
  return enemyRenderData;
}

void draw_darkness(struct Renderer *_renderer) {
  SDL_Renderer *renderer = _renderer->renderer;
  int sh = _renderer->sh;
  for (int y = 0; y < sh / 2; y++) {
    SDL_Rect rect;
    rect.x = 0;
    rect.w = 720 * 1.5 + 3;
    rect.y = y;
    rect.h = 2;
    int c = 128 - y / 5;
    if (c < 0) c = 0;
    SDL_SetRenderDrawColor(renderer, c, c, c, 255);
    SDL_RenderFillRect(renderer, &rect);
    rect.y = sh - y;
    SDL_RenderFillRect(renderer, &rect);
  }
}

void draw_walls(struct Renderer *_renderer, struct Player player, struct Enemy enemy, struct World *world) {
  int csize = 8;
  SDL_Renderer *renderer = _renderer->renderer;
  double pa = -player.dir;
  int sh = _renderer->sh;
  struct EnemyRenderData enemyRenderData = get_enemy_render_data(player, enemy);
  double enemy_dist = enemyRenderData.dist;
  int x1 = enemyRenderData.x1;
  int x2 = enemyRenderData.x2;
  for (int i = 0; i < 360; i++) {
    double px = player.position.x;
    double py = player.position.y;
    double da = ((i - 180) / 4.f) / (180.f / M_PI);
    double ra = pa + da;
    double rx = px;
    double ry = py;
    bool isEnemy = false;
    double length = 0;
    struct HitData hitData = {.block = AIR};
    while (hitData.block == AIR) {
      struct Vector2 next_pt = next_point(world, player.mapid, ra, rx, ry);
      rx = next_pt.x;
      ry = next_pt.y;
      struct Vector2 player_to_next_pt = {
        .x = rx - player.position.x,
        .y = ry - player.position.y
      };
      length = Vector2_length(&player_to_next_pt);
      hitData = hit(world, player.mapid, rx, ry, ra);
    }
    if (enemy.mapid == player.mapid && enemy_dist < length && x1 < i && i < x2) {
      isEnemy = true;
    }
    SDL_SetRenderDrawColor(renderer, 128, 0, 0, 255);
    SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
    double dist = sqrt(pow(rx - px, 2) + pow(ry - py, 2));
    int height = 300 / (dist * cos(da));
    SDL_Rect rect;
    rect.x = 720 - i*2;
    rect.x = 1080 - i*3;
    rect.w = 3;
    rect.y = (sh - height) / 2.f;
    rect.h = height;
    SDL_Rect src;
    src.x = hitData.pixel;
    src.w = 1;
    src.y = 0;
    src.h = 128;
    if (hitData.block == WALL) {
      SDL_RenderCopy(renderer, wall, &src, &rect);
    }
    else if (hitData.block == PORTAL) {
      int digit = get_portal_digit(hitData.data);
      if (digit != 10) {
        src.x = 128 * (digit + 1) + hitData.pixel;
      }
      SDL_RenderCopy(renderer, portals, &src, &rect);
    }
    if (isEnemy) {
      SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
      SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
      double dist = enemy_dist;
      int height = 300 / dist;
      SDL_Rect rect;
      rect.x = 720 - i*2;
      rect.x = 1080 - i*3;
      rect.w = 3;
      rect.y = (sh - height) / 2.f;
      rect.h = height;
      SDL_Rect src;
      src.x = (int)(128.f * (i - x2) / (double)(x1 - x2));
      src.w = 1;
      src.y = 0;
      src.h = 128;
      SDL_RenderCopy(renderer, enemy_texture, &src, &rect);
    }
    /*if (hitData.side == VERTICAL) {
      //SDL_RenderCopy(renderer, wall, &src, &rect);
      //SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    }
    if (hitData.side != ALL) {
      //SDL_RenderFillRect(renderer, &rect);
    }*/
    //SDL_RenderDrawLineF(renderer, rect.x + 3, rect.y + 3, prx, pry);
  }

}
