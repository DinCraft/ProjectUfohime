#ifndef PLAYER_H
#define PLAYER_H

#include <vector2.h>
#include "stdbool.h"

struct Player
{
  int health;
  int maxHealth;
  int mapid;
  struct Vector2 position;
  struct Vector2 velocity;
  double dir;
  bool isMoving;
};

struct Player Player_init();

void Player_input(struct Player *player, const unsigned char* keys, int mdx);

#endif
