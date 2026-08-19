#ifndef BLOCK_H
#define BLOCK_H

#include "bullet.h"

enum BlockType {
  BT_EMPTY, BT_WALL, BT_OUTPUT, BT_TERMINAL, BT_MIRROR
};

struct Block {
  enum BlockType type;
  int index;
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
  char str[50];
  int w, h;
  bool isActive;
};

struct MirrorBlock {
  struct Vector2i position;
  // this and next in enum are valid
  enum Direction direction;
  bool isActive;
};

void OutputBlock_update(struct OutputBlock *outputBlock, struct Bullet *bullet);

#endif //BLOCK_H
