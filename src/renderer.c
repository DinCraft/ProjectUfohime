#include "SDL_pixels.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_timer.h"
#include "block.h"
#include "vector2.h"
#include <math.h>
#include <renderer.h>
#include <raycaster.h>
#include <stdio.h>
#include <stdlib.h>

SDL_Texture *wall;
SDL_Texture *portals;
SDL_Texture *enemy_texture;
SDL_Texture *bullets_texture;

SDL_Surface *parse_image() {
  SDL_Surface *temp = SDL_LoadBMP("bullets.bmp");
  int w = 16 * 16;
  int h = 16;
  SDL_Surface *enemy_surface = SDL_CreateRGBSurfaceWithFormat(0, w, h, 32, SDL_PIXELFORMAT_RGBA8888);
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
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
  SDL_Surface *bullet_surface = parse_image(); 
  bullets_texture = SDL_CreateTextureFromSurface(sdl_renderer, bullet_surface);
  return renderer;
}

void draw_grid(struct Renderer *_renderer, struct World *world, int mapid) {
  SDL_Renderer *renderer = _renderer->renderer;
  SDL_SetRenderDrawColor(renderer, 0, 0, 128, 255);
  int length = 32;
  int csize = 16;
  for (int x = 0; x < length + 1; x++) {
    //SDL_RenderDrawLineF(renderer, x * csize, 0, x * csize, length * csize);
  }
  for (int y = 0; y < length + 1; y++) {
    //SDL_RenderDrawLineF(renderer, 0, y * csize, csize * length, y * csize);
  }
  for (int y = 0; y < length; y++) {
    for (int x = 0; x < length; x++) {
      if (world->blocks[y][x].type != BT_EMPTY) {
        SDL_Rect rect;
        rect.x = x * csize;
        rect.y = y * csize;
        rect.w = csize;
        rect.h = csize;
        //SDL_RenderFillRect(renderer, &rect);
      }
    }
  }
}

/*
struct EnemyRenderData get_enemy_render_data(struct Player player, struct Bullet *bullet) {
  struct Vector2 enemy_in_player_system 
    = to_camera_coordinate_system(player.position, -player.dir, bullet->position);

  double y1 = enemy_in_player_system.y + 0.5;
  double y2 = enemy_in_player_system.y - 0.5;
  double x = enemy_in_player_system.x;
  // -1 < tg1 < 1 <=> 0 < screen.x < 360
  double a2 = atan2(y1, x);
  double a1 = atan2(y2, x);
  //printf("a1 = %f; a2 = %f\n", a1, a2);
  int x1 = -1;
  int x2 = -1;
  double d1 = ((0 - 180) / 4.f) / (180.f / M_PI);
  double d2 = ((360 - 180) / 4.f) / (180.f / M_PI);
  int total = 0;
  int counter = 0;
  bool inc = false;
  //for (int i = 0; i < 360; i++) {
  for (int i = -180; i < 540; i++) {
    double da = ((i - 180) / 4.f) / (180.f / M_PI);
    //if (i == 0 || i == 359) printf("da = %f\n", da);
    // -pi/4 < da < pi/4
    if (i >= 0 && i < 360) {
      if (da > a1 && x1 == -1) {
        x1 = i;
        inc = true;
      }
      if (da > a2 && x2 == -1) {
        x2 = i;
        inc = false;
      }
      if (inc) counter++;
    }
    if (da > a1 && da < a2) total++;
  }
  //double r = (double)counter / (double)total;
  //printf("r = %f\n", r);
  if (x1 < 180) x1 = x1 + (180 - x1) * 2;
  else x1 = x1 - (x1 - 180) * 2;

  if (x2 < 180) x2 = x2 + (180 - x2) * 2;
  else x2 = x2 - (x2 - 180) * 2;
  if (x1 > x2) {
    int temp = x1;
    x1 = x2;
    x2 = temp;
  }
  if (a1 > d1 && a1 < d2 && a2 > d2) {
    x2 = x1;
    x1 = 0;
  }
  printf("x1 = %d; x2 = %d; a1 = %f; a2 = %f\n", x1, x2, a1, a2);
  if (fabs(a1 - d2) < 0.01 && a2 > d2) {
    printf("this bug\n");
    x1 = -1;
    x2 = -1;
  }
  if (fabs(a2 - d2) < 0.005 && x2 < x1) {
    printf("this bug 2\n");
    x2 = x1;
    x1 = -1;
    printf("x1 = %d; x2 = %d; a1 = %f; a2 = %f\n", x1, x2, a1, a2);
    printf("-\n");
    //x1 = -1;
    //x2 = -1;
  }
  struct Vector2 dist = {
    .x = player.position.x - bullet->position.x,
    .y = player.position.y - bullet->position.y
  };
  struct EnemyRenderData enemyRenderData = {
    .dist = Vector2_length(&dist),
    .x1 = x1,
    .x2 = x2,
  };
  return enemyRenderData;
}
*/

double get_enemy_render_data_2(struct Player player, struct Bullet *bullet, int objects[360]) {
  struct Vector2 enemy_in_player_system 
    = to_camera_coordinate_system(player.position, -player.dir, bullet->position);

  double y1 = enemy_in_player_system.y + 0.5;
  double y2 = enemy_in_player_system.y - 0.5;
  double x = enemy_in_player_system.x;
  for (int i = 0; i < 360; i++) objects[i] = -1;
  // -1 < tg1 < 1 <=> 0 < screen.x < 360
  double a2 = atan2(y1, x);
  double a1 = atan2(y2, x);
  //printf("a1 = %f; a2 = %f\n", a1, a2);
  int x1 = -1;
  int x2 = -1;
  double d1 = ((0 - 180) / 4.f) / (180.f / M_PI);
  double d2 = ((360 - 180) / 4.f) / (180.f / M_PI);
  struct Vector2 bp = {
    .x = player.position.x - bullet->position.x,
    .y = player.position.y - bullet->position.y
  };
  if (x < 1.2 && Vector2_length(&bp) > 3) return 1000;
  bool start_texture = false;
  int counter = -1;
  //for (int i = 0; i < 360; i++) {
  int i1 = -1, i2 = -1;
  for (int i = -180; i < 540; i++) {
    double da = ((i - 180) / 4.f) / (180.f / M_PI);
    //if (i == 0 || i == 359) printf("da = %f\n", da);
    // -pi/4 < da < pi/4
    if (da > a1 && da < a2) {
      if (!start_texture) {
        start_texture = true;
        i1 = i;
        counter++;
      }
      else {
        counter++;
      }
    }
    if (da >= a2) {
      start_texture = false;
      i2 = i;
    }
  }
  int texture_size = 16;
  double texture_increment = (double) texture_size / (double) counter;
  double texture_coordinate = 0;
  for (int i = i1; i < i2; i++) {
    if (i >= 0 && i < 360 && texture_coordinate < 16) {
      objects[360 - i] = texture_coordinate;
    }
    texture_coordinate += texture_increment;
  }
  return x;
  //return Vector2_length(&bp);
}


void draw_walls(struct Renderer *_renderer, struct World *world) {
  int csize = 16;
  SDL_Renderer *renderer = _renderer->renderer;
  struct Player player = world->player;
  double pa = -player.dir;
  int sh = _renderer->sh;
  int (*bullets_render_data)[360] = _renderer->bullets_render_data;
  //struct EnemyRenderData enemyRenderData = get_enemy_render_data(player, bullet);
  double bullet_dists[50];
  for (int i = 0; i < 50; i++) {
    bullet_dists[i] = get_enemy_render_data_2(player, &world->bullets[i], bullets_render_data[i]);
  }
  //double enemy_dist = enemyRenderData.dist;
  //int x1 = enemyRenderData.x1;
  //int x2 = enemyRenderData.x2;
  for (int i = 0; i < 360; i++) {
    double px = player.position.x;
    double py = player.position.y;
    double da = ((i - 180) / 4.f) / (180.f / M_PI);
    double ra = pa + da;
    double rx = px;
    double ry = py;
    bool isEnemy = false;
    double length = 0;
    struct HitData hitData = {.type = BT_EMPTY};
    while (hitData.type == BT_EMPTY) {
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
    /*if (enemy_dist < length && x1 < i && i < x2) {
      isEnemy = true;
    }*/
    SDL_SetRenderDrawColor(renderer, 128, 0, 0, 255);
    SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
    int height = 300 / (length * cos(da));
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
    if (hitData.type == BT_WALL) {
      SDL_RenderCopy(renderer, wall, &src, &rect);
    }
    for (int j = 49; j >= 0; j--) {
      if (!world->bullets[j].is_active) continue;
      double this_dist = bullet_dists[j];
      if (bullets_render_data[j][i] != -1 && length > this_dist) {
        SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
        SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
        double dist = this_dist;
        int height = 300 / dist;
        SDL_Rect rect;
        rect.x = 720 - i*2;
        rect.x = 1080 - i*3;
        rect.w = 3;
        rect.y = (sh - height) / 2.f;
        rect.h = height;
        SDL_Rect src;
        src.x = (world->bullets[j].color * 16) + (int)bullets_render_data[j][i];
        //src.x = (int)bullets_render_data[j][i];
        src.w = 1;
        src.y = 0;
        src.h = 16;
        SDL_RenderCopy(renderer, bullets_texture, &src, &rect);
      }
    }
    //if (hitData.side == VERTICAL) {
      //SDL_RenderCopy(renderer, wall, &src, &rect);
      //SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    //}
    //if (hitData.side != ALL) {
      //SDL_RenderFillRect(renderer, &rect);
    //}
    //SDL_RenderDrawLineF(renderer, rect.x + 3, rect.y + 3, prx, pry);
  }

  {
  }
}

/*
void draw_walls(struct Renderer *_renderer, struct World *world) {
  int csize = 8;
  SDL_Renderer *renderer = _renderer->renderer;
  struct Player player = world->player;
  struct Bullet *bullet = &world->bullet;
  double pa = -player.dir;
  int sh = _renderer->sh;
  struct EnemyRenderData enemyRenderData = get_enemy_render_data(player, bullet);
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
    struct HitData hitData = {.type = BT_EMPTY};
    while (hitData.type == BT_EMPTY) {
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
    if (enemy_dist < length && x1 < i && i < x2) {
      isEnemy = true;
    }
    SDL_SetRenderDrawColor(renderer, 128, 0, 0, 255);
    SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
    int height = 300 / (length * cos(da));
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
    if (hitData.type == BT_WALL) {
      SDL_RenderCopy(renderer, wall, &src, &rect);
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
      src.x = (int)(16.f * (i - x2) / (double)(x1 - x2));
      src.w = 1;
      src.y = 0;
      src.h = 16;
      SDL_RenderCopy(renderer, bullet_texture, &src, &rect);
    }
    //if (hitData.side == VERTICAL) {
      //SDL_RenderCopy(renderer, wall, &src, &rect);
      //SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
    //}
    //if (hitData.side != ALL) {
      //SDL_RenderFillRect(renderer, &rect);
    //}
    //SDL_RenderDrawLineF(renderer, rect.x + 3, rect.y + 3, prx, pry);
  }
*/
