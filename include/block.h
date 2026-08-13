#ifndef BLOCK_H
#define BLOCK_H

enum BlockType {
  BT_EMPTY, BT_WALL
};

struct Block {
  enum BlockType type;
};


#endif //BLOCK_H
