#ifndef WORLD_H
#define WORLD_H

#include "bullet.h"
#include <enemy.h>
#include <player.h>
#include <block.h>

struct World {
  struct Block blocks[126][126];
  struct Player player;
  struct Bullet bullets[50];
  struct Enemy enemy;
};

void Player_update(struct World *world, const unsigned char* keys, int mdx, double dt);

void import_world(struct World *world);

bool update_bullets(struct World *world, double dt);

#endif //WORLD_H
