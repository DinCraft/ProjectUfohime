#include "block.h"
#include "vector2.h"
#include <SDL2/SDL_surface.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <world.h>
#include <bullet.h>

extern double dt;

bool can_move(struct World *world, struct Vector2 *position, int *_mapid, struct Vector2 v) {
  struct Vector2 nextPos = {
    .x = position->x + v.x * 2,
    .y = position->y + v.y * 2
  };
  int tile = world->blocks[(int)nextPos.y][(int)nextPos.x].type;
  if (tile != BT_EMPTY) {
    /*if (tile == PORTAL) {
      int x, y, mapid;
      int data = world->maps[*_mapid].data[(int)nextPos.y][(int)nextPos.x];
      get_portal_data(data, &mapid, &x, &y);
      printf("mapid = %d\n", mapid);
      (*_mapid) = mapid;
      position->x = x;
      position->y = y;
      return true;
    }*/
    return false;
  }
  return true;
}

void Player_update(struct World *world, const unsigned char* keys, int mdx)
{
  struct Player *player = &world->player;
  Player_input(player, keys, mdx);
	Vector2_norm(&player->velocity);
	Vector2_rotate(&player->velocity, player->dir - M_PI / 2.f);
	Vector2_multiply_by_value(&player->velocity, 0.1 * dt);
  struct Vector2 vx = {.x = player->velocity.x, .y = 0};
  struct Vector2 vy = {.x = 0, .y = player->velocity.y};
  
  bool move_x = can_move(world, &player->position, &player->mapid, vx);
  bool move_y = can_move(world, &player->position, &player->mapid, vy);
  if (!move_x) {
    player->velocity.x = 0;
  }
  if (!move_y) {
    player->velocity.y = 0;
  }
  
  Vector2_add(&player->position, &player->velocity);
	if (player->dir > 2 * M_PI) {
		player->dir -= 2 * M_PI;
	}
	if (player->dir < 0) {
		player->dir += 2 * M_PI;
	}
	// printf("angle: %f\n", player->dir);
	//Vector2_print(&player->position);
}

void import_world(struct World *world) {
  SDL_Surface *temp = SDL_LoadBMP("stage1.bmp");
  int w = temp->w;
  int h = temp->h;
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      Uint32 pixel_value = *(Uint32 *)((Uint8 *)temp->pixels + y * temp->pitch + x * 3);
      Uint8 r, g, b;
      SDL_GetRGB(pixel_value, temp->format, &r, &g, &b);
      //printf("x = %d, y = %d\n", x, y);
      //printf("r = %d, g = %d, b = %d\n", r, g, b);
      //printf("-\n");
      struct Block block = {
        //.d = 0
      };
      if ((r == 0 && g == 0 && b == 0) || (r == 128 && g == 128 && b == 128)) {
        block.type = BT_EMPTY;
      }
      else if (r == 255 && g == 0 && b == 0) {
        block.type = BT_OUTPUT;
      }
      else if (r == 128 && g == 0 && b == 255) {
        block.type = BT_TERMINAL;
      }
      else {
        block.type = BT_WALL;
      }
      world->blocks[y][x] = block;
    }
  }
  struct OutputBlock outputBlock = {
    .isActive = true,
    .position = {
      .x = 14,
      .y = 17
    },
    .direction = D_DOWN,
    .bulletSpeed = 1,
    .reloadTime = 50,
    .thisReloadTime = 0,
    .color1 = BC_RED,
    .colorsAmount = 1
  };
  World_add_output_block(world, outputBlock);

  struct TerminalBlock terminalBlock = {
    .isActive = true,
    .position = {
      .x = 4,
      .y = 19
    },
    .str = "Hello, hello! It's a wonderful day!"
  };
  World_add_terminal_block(world, terminalBlock);

  int c = 0;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 10; j++) {
      struct Bullet bi = {
        .is_active = true,
        .color = rand() % 16,
        .velocity = {
          .x = 0, .y = 0
        },
        .position = {
          .x = 8 + i * 2, .y = 12 + j * 2 
          //.x = 22, .y = 20
        }
      };
      //world->bullets[c] = bi;
      //c++;
    }
  }
}

void World_add_output_block(struct World *world, struct OutputBlock outputBlock) {
  int bx = outputBlock.position.x;
  int by = outputBlock.position.y;
  struct OutputBlock *outputBlocks = world->entityBlocks.outputBlocks;
  int index = -1;
  for (int i = 0; i < 50; i++) {
    if (!(outputBlocks[i].isActive)) {
      index = i;
      outputBlocks[i] = outputBlock;
      break;
    }
  }
  struct Block block = {
    .type = BT_OUTPUT,
    .index = index
  };
  world->blocks[by][bx] = block;
}

void World_add_terminal_block(struct World *world, struct TerminalBlock terminalBlock) {
  int bx = terminalBlock.position.x;
  int by = terminalBlock.position.y;
  struct TerminalBlock *terminalBlocks = world->entityBlocks.terminalBlocks;
  int index = -1;
  for (int i = 0; i < 50; i++) {
    if (!(terminalBlocks[i].isActive)) {
      index = i;
      terminalBlocks[i] = terminalBlock;
      break;
    }
  }
  struct Block block = {
    .type = BT_TERMINAL,
    .index = index
  };
  world->blocks[by][bx] = block;
}

bool update_bullets(struct World *world) {
  struct Player *player = &world->player;
  for (int i = 0; i < 50; i++) {
    struct Bullet *bullet = &world->bullets[i];
    Bullet_update(bullet, player, dt);
    if ((bullet)->player_dist < 0.5 && bullet->is_active) {
      player->health -= 10;
      bullet->is_active = false;
      if (player->health <= 0) {
        return true;
      }
    }
    struct Vector2 bullet_position = bullet->position;
    int bx = bullet_position.x;
    int by = bullet_position.y;
    if (world->blocks[by][bx].type == BT_WALL) {
      bullet->is_active = false;
    }
  }
  qsort(world->bullets, 50, sizeof(struct Bullet), Bullet_player_dist_cmp);
  return false;
}

void World_update(struct World *world) {
  World_update_output_blocks(world);
}

void World_add_bullet(struct World *world, struct Bullet bullet) {
  for (int i = 0; i < 50; i++) {
    if (!(world->bullets[i].is_active)) {
      world->bullets[i] = bullet;
      break;
    }
  }
}

void World_update_output_blocks(struct World *world) {
  struct OutputBlock *outputBlocks = world->entityBlocks.outputBlocks;
  for (int i = 0; i < 50; i++) {
    if (outputBlocks[i].isActive) {
      struct Bullet bullet;
      OutputBlock_update(&outputBlocks[i], &bullet);
      if (bullet.is_active) {
        World_add_bullet(world, bullet);
      }
    }
  }
}



