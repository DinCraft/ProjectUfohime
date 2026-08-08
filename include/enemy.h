#ifndef ENEMY_H
#define ENEMY_H

#include <player.h>
#include <vector2.h>

struct Enemy {
  int mapid;
  struct Vector2 position;
  struct Vector2 velocity; 
};

#endif //ENEMY_H
