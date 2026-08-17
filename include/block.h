#ifndef BLOCK_H
#define BLOCK_H

#include "SDL_render.h"
#include "bullet.h"

enum BlockType {
  BT_EMPTY, BT_WALL, BT_OUTPUT, BT_TERMINAL
};

struct Block {
  enum BlockType type;
  int index;
};

enum Direction {
  D_RIGHT, D_DOWN, D_LEFT, D_UP
};

struct OutputBlock {
  struct Vector2i position;
  enum Direction direction;
  enum BulletColor color1;
  enum BulletColor color2;
  int colorsAmount;
  double reloadTime;
  double thisReloadTime;
  int bulletSpeed;
  //used to indicate wheather it's logic needs to be updated
  bool isActive;
};

struct TerminalBlock {
  struct Vector2i position;
  const char *str;
  SDL_Texture *texture;
  int w, h;
  bool isActive;
};

void OutputBlock_update(struct OutputBlock *outputBlock, struct Bullet *bullet);

#endif //BLOCK_H
