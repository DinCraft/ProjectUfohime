#include "block.h"
#include "vector2.h"
#include <SDL2/SDL_surface.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <world.h>
#include <bullet.h>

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

void Player_update(struct World *world, const unsigned char* keys, int mdx, double dt)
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
      if ((r == 0 && g == 0 && b == 0) || (r == 128 && g == 128 && b == 128)) {
        world->blocks[y][x].type = BT_EMPTY;
      }
      else {
        world->blocks[y][x].type = BT_WALL;
      }
    }
  }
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
      world->bullets[c] = bi;
      c++;
    }
  }
}


bool update_bullets(struct World *world, double dt) {
  for (int i = 0; i < 50; i++) {
    Bullet_update(&world->bullets[i], &world->player, dt);
    if ((&world->bullets[i])->player_dist < 0.5 && (&world->bullets[i])->is_active) {
      return true;
    }
  }
  qsort(world->bullets, 50, sizeof(struct Bullet), Bullet_player_dist_cmp);
  return false;
}

