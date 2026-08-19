#include "SDL_pixels.h"
#include "SDL_rect.h"
#include "SDL_render.h"
#include "SDL_surface.h"
#include "SDL_timer.h"
#include "block.h"
#include "vector2.h"
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_ttf.h>
#include <math.h>
#include <renderer.h>
#include <raycaster.h>
#include <stdio.h>
#include <stdlib.h>

SDL_Texture *wall;
SDL_Texture *output_texture;
SDL_Texture *terminal_texture;
SDL_Texture *mirror_left_texture, *mirror_right_texture, *mirror_x_texture;
SDL_Texture *enemy_texture;
SDL_Texture *bullets_texture;
SDL_Texture *part_empty, *part_iii, *part_output, *part_red;
struct UiConfig uiConfig;
struct TerminalTextures terminalTextures;

SDL_Surface *parse_image(const char *path, int w, int h) {
  SDL_Surface *temp = SDL_LoadBMP(path);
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
  int rh = 600;
  int rw = 800;
  double heightRatio = (double)sh / (double)rh;
  int actualWidth = (double)rw * heightRatio;
  struct Renderer renderer = {
    .sw = sw,
    .sh = sh,
    .renderer = sdl_renderer,
    .rw = rw,
    .rh = rh,
    .real_rw = heightRatio * rw,
    .real_rh = heightRatio * rh,
    .sizeMult = heightRatio,
    .dx = (sw - actualWidth) / 2.f
  };
  SDL_Surface *surface = SDL_LoadBMP("test2.bmp");
  wall = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = SDL_LoadBMP("terminal.bmp");
  terminal_texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = parse_image("bullets.bmp", 256, 16); 
  bullets_texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = parse_image("assets/part_empty.bmp", 128, 128);
  part_empty = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = parse_image("assets/part_iii.bmp", 128, 128);
  part_iii = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = parse_image("assets/part_output.bmp", 128, 128);
  part_output = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = parse_image("assets/part_red.bmp", 128, 128);
  part_red = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = SDL_LoadBMP("mirror_left.bmp");
  mirror_left_texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = SDL_LoadBMP("mirror_right.bmp");
  mirror_right_texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
  surface = SDL_LoadBMP("mirror_x.bmp");
  mirror_x_texture = SDL_CreateTextureFromSurface(sdl_renderer, surface);
  SDL_FreeSurface(surface);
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
  if (!((d1 < a1 && a1 < d2) || (d1 < a2 && a2 < d2))) return 1000;
  struct Vector2 bp = {
    .x = player.position.x - bullet->position.x,
    .y = player.position.y - bullet->position.y
  };
  //if (x < 2 && Vector2_length(&bp) > 3) return 1000;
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


struct BlockHit draw_walls(struct Renderer *_renderer, struct World *world) {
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
  int real_rw = _renderer->real_rw;
  int real_rh = _renderer->real_rh;
  double sizeMult = _renderer->sizeMult;
  int dx = _renderer->dx;
  double stripeWidth = (double)real_rw / 360.f;
  double currentStripe = real_rw + dx;
  struct BlockHit blockHit;
  for (int i = 0; i < 360; i++) {
    double px = player.position.x;
    double py = player.position.y;
    double da = ((i - 180) / 4.f) / (180.f / M_PI);
    double ra = pa + da;
    double rx = px;
    double ry = py;
    bool isEnemy = false;
    double length = 0;
    struct HitData hitData = {.block.type = BT_EMPTY};
    while (hitData.block.type == BT_EMPTY) {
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
    if (i == 180) {
      blockHit.block = hitData.block;
      blockHit.length = length;
    }
    /*if (enemy_dist < length && x1 < i && i < x2) {
      isEnemy = true;
    }*/
    SDL_SetRenderDrawColor(renderer, 128, 0, 0, 255);
    SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
    int height = 300 / (length * cos(da));
    SDL_Rect rect;
    //rect.x = 720 - i*2;
    //rect.x = 1080 - i*3;
    rect.x = currentStripe;
    rect.w = stripeWidth;
    rect.y = (sh - height) / 2.f;
    rect.h = height;
    SDL_Rect src;
    src.x = hitData.pixel;
    src.w = 1;
    src.y = 0;
    src.h = 128;
    if (hitData.block.type == BT_WALL) {
      SDL_RenderCopy(renderer, wall, &src, &rect);
    }
    else if (hitData.block.type == BT_OUTPUT) {
      SDL_RenderCopy(renderer, part_empty, &src, &rect);
      SDL_RenderCopy(renderer, part_red, &src, &rect);
      SDL_RenderCopy(renderer, part_output, &src, &rect);
      SDL_RenderCopy(renderer, part_iii, &src, &rect);
    }
    else if (hitData.block.type == BT_TERMINAL) {
      SDL_RenderCopy(renderer, terminal_texture, &src, &rect);
    }
    else if (hitData.block.type == BT_MIRROR) {
      enum Direction rayDir = hitData.direction;
      int index = hitData.block.index;
      enum Direction blockDir = world->entityBlocks.mirrorBlocks[index].direction;
      if (rayDir == D_LEFT) {
        if (blockDir == D_UP || blockDir == D_RIGHT) {
          SDL_RenderCopy(renderer, mirror_x_texture, &src, &rect);
        }
        else if (blockDir == D_LEFT) {
          SDL_RenderCopy(renderer, mirror_left_texture, &src, &rect);
        }
        else {
          SDL_RenderCopy(renderer, mirror_right_texture, &src, &rect);
        }
      }
      else if (rayDir == D_UP)  {
        if (blockDir == D_RIGHT || blockDir == D_DOWN) {
          SDL_RenderCopy(renderer, mirror_x_texture, &src, &rect);
        }
        else if (blockDir == D_UP) {
          SDL_RenderCopy(renderer, mirror_left_texture, &src, &rect);
        }
        else {
          SDL_RenderCopy(renderer, mirror_right_texture, &src, &rect);
        }
      }
      else if (rayDir == D_RIGHT)  {
        if (blockDir == D_DOWN || blockDir == D_LEFT) {
          SDL_RenderCopy(renderer, mirror_x_texture, &src, &rect);
        }
        else if (blockDir == D_RIGHT) {
          SDL_RenderCopy(renderer, mirror_left_texture, &src, &rect);
        }
        else {
          SDL_RenderCopy(renderer, mirror_right_texture, &src, &rect);
        }
      }
      else {
        if (blockDir == D_LEFT || blockDir == D_UP) {
          SDL_RenderCopy(renderer, mirror_x_texture, &src, &rect);
        }
        else if (blockDir == D_DOWN) {
          SDL_RenderCopy(renderer, mirror_left_texture, &src, &rect);
        }
        else {
          SDL_RenderCopy(renderer, mirror_right_texture, &src, &rect);
        }
      }
    }
    for (int j = 49; j >= 0; j--) {
      if (!world->bullets[j].is_active) continue;
      double this_dist = bullet_dists[j];
      if (bullets_render_data[j][i] != -1 && length > this_dist) {
        SDL_SetRenderDrawColor(renderer, 0, 128, 0, 255);
        SDL_RenderDrawLineF(renderer, px * csize, py * csize, rx * csize, ry * csize);
        double dist = this_dist;
        int height = 300 / dist;
        rect.x = currentStripe;
        rect.w = stripeWidth;
        rect.y = (sh - height) / 2.f;
        rect.h = height;
        SDL_Rect src;
        src.x = (world->bullets[j].color * 16) + (int)bullets_render_data[j][i];
        src.w = 1;
        src.y = 0;
        src.h = 16;
        SDL_RenderCopy(renderer, bullets_texture, &src, &rect);
      }
    }
    currentStripe -= stripeWidth;
  }

  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_Rect blackRect = {
    .x = 0,
    .y = 0,
    .w = dx,
    .h = sh
  };
  SDL_RenderFillRect(renderer, &blackRect);
  blackRect.x = dx + real_rw;
  SDL_RenderFillRect(renderer, &blackRect);
  return blockHit;
}

void draw_health(struct Renderer *_renderer, struct Digits *digits, struct Player player) {
  SDL_Renderer *renderer = _renderer->renderer;
  int dx = _renderer->dx;
  double sizeMult = _renderer->sizeMult;
  struct HealthUiConfig config = uiConfig.healthUiConfig;
  {
    double health = player.health;
    double maxHealth = player.maxHealth;
    double healthRatio = health / maxHealth;
    int length = config.width;
    SDL_Rect border = {
      .x = dx + config.rectX * sizeMult,
      .y = config.rectY * sizeMult,
      .w = (double)length * sizeMult,
      .h = (double)config.height * sizeMult
    };
    SDL_Rect filled = {
      .x = dx + config.rectX * sizeMult,
      .y = config.rectY * sizeMult,
      .w = (int)(length * sizeMult * healthRatio),
      .h = (double)config.height * sizeMult
    };
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &filled);
    SDL_RenderDrawRect(renderer, &border);
  }

  {
    int digits_amount = 1;
    int health = player.health;
    if (health >= 10 && health < 100) digits_amount = 2;
    else if (health == 100) digits_amount = 3;

    for (int i = 0; i < digits_amount; i++) {
      int current = health % 10;
      health /= 10;
      SDL_Rect src = {
        .x = current * 24,
        .w = 24,
        .h = 48,
        .y = 0
      };
      SDL_Rect dst = {
        .x = (dx + (config.rectX + config.width) * sizeMult) - i * 24 - 24,
        .y = config.rectY * sizeMult - config.height * 0.5 - 48,
        .w = 24,
        .h = 48
      };
      if (player.health > 20) {
        SDL_RenderCopy(renderer, digits->yellow_digits, &src, &dst);
      }
      else {
        SDL_RenderCopy(renderer, digits->red_digits, &src, &dst);
      }
    }
  }
}

void init_uiconfig() {
  struct HealthUiConfig healthUiConfig = {
    .rectX = 20,
    .rectY = 570,
    .width = 100,
    .height = 10,
    .fontSize = 24
  };
  uiConfig.healthUiConfig = healthUiConfig;
}

void init_digits(struct Renderer *_renderer, struct Digits *digits) {
  SDL_Renderer *renderer = _renderer->renderer;
  TTF_Font* font = TTF_OpenFont("UbuntuMono-Regular.ttf", 48);
  if (!font) {
    printf("Font failed to load: %s\n", TTF_GetError());
  }
  SDL_Color yellow = {255, 216, 0, 255};
  SDL_Surface* textSurface 
    = TTF_RenderText_Blended(
        font,
        "0123456789",
        yellow
      );
  digits->yellow_digits = SDL_CreateTextureFromSurface(renderer, textSurface);
  SDL_FreeSurface(textSurface);
  SDL_Color red = {255, 0, 0, 255};
  textSurface =
    TTF_RenderText_Blended(
        font,
        "0123456789",
        red
      );
  digits->red_digits = SDL_CreateTextureFromSurface(renderer, textSurface);
  SDL_FreeSurface(textSurface);
}

void draw_terminal(
    struct Renderer *_renderer, struct World *world, int terminal_index) {
  SDL_Renderer *renderer = _renderer->renderer;
  struct TerminalBlock *terminal =
    &world->entityBlocks.terminalBlocks[terminal_index];
  int dx = _renderer->dx;
  double sizeMult = _renderer->sizeMult;
  SDL_Rect dst = {
    .x = dx + 10,
    .y = 10,
    .w = terminal->w * sizeMult,
    .h = terminal->h * sizeMult
  };
  SDL_RenderCopy(renderer, terminalTextures.textures[terminal_index][0], NULL, &dst);
}

void init_terminals(struct Renderer *_renderer, struct World *world) {
  SDL_Renderer *renderer = _renderer->renderer;
  TTF_Font* font = TTF_OpenFont("UbuntuMono-Regular.ttf", 48);
  if (!font) {
    printf("Font failed to load: %s\n", TTF_GetError());
  }
  SDL_Color black = {0, 0, 0, 255};
  for (int i = 0; i < 50; i++) {
    struct TerminalBlock *terminal = &world->entityBlocks.terminalBlocks[i];
    if (!terminal->isActive) continue;
    SDL_Surface* textSurface 
      = TTF_RenderText_Blended(
          font,
          terminal->str,
          black
        );
    printf("Terminal init: %s\n", terminal->str);
    terminalTextures.textures[i][0] = 
      SDL_CreateTextureFromSurface(renderer, textSurface);
    terminal->w = textSurface->w;
    terminal->h = textSurface->h;
    SDL_FreeSurface(textSurface);
  }
}

