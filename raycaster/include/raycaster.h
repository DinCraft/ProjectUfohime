#ifndef RAYCASTER_H
#define RAYCASTER_H

#include <world.h>
#include <vector2.h>
#include <block.h>

enum Side {
  VERTICAL, HORIZONTAL, ALL
};

struct HitData {
  struct Block block;
  int pixel;
  enum Side side;
  enum Direction direction;
};

double ray(struct World *world, int mapid, double ra, double ox, double oy);

struct Vector2 next_point(struct World *world, int mapid, double ra, double ox, double oy);

struct HitData hit(struct World *world, int mapid, double rx, double ry, double ra);

#endif //RAYCASTER_H
