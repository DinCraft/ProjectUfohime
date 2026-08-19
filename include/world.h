#ifndef WORLD_H
#define WORLD_H

#include "bullet.h"
#include <enemy.h>
#include <player.h>
#include <block.h>

struct EntityBlocks {
  struct OutputBlock outputBlocks[50];
  struct TerminalBlock terminalBlocks[50];
  struct MirrorBlock mirrorBlocks[50];
};

struct World {
  struct Block blocks[126][126];
  struct EntityBlocks entityBlocks;
  struct Player player;
  struct Bullet bullets[50];
  struct Enemy enemy;
};

void Player_update(struct World *world, const unsigned char* keys, int mdx);

void import_world(struct World *world);

bool update_bullets(struct World *world);

void World_update(struct World *world);

void World_add_bullet(struct World *world, struct Bullet bullet);

void World_update_output_blocks(struct World *world);

void World_add_output_block(struct World *world, struct OutputBlock outputBlock);

void World_add_mirror_block(struct World *world, struct MirrorBlock mirrorBlock);

void World_add_terminal_block(struct World *world, struct TerminalBlock terminalBlock);

#endif //WORLD_H
