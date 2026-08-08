#include <math.h>
#include <raycaster.h>
#include <stdbool.h>
#include <stdio.h>

/*
  * ra - ray angle in radians counter-clockwise from 3hrs
  */
double ray(struct World *world, int mapid, double ra, double ox, double oy) {
  double rx = ox;
  double ry = oy;
  int block = 0;
  while (!block) {
    struct Vector2 next_pt = next_point(world, mapid, ra, rx, ry);
    rx = next_pt.x;
    ry = next_pt.y;
    //block = hit(map, rx, ry);
    /*if (rx < 0 || rx > 17 || ry < 0 || ry > 17) {
      break;
    }*/
  }
  double dist = sqrt(pow(rx - ox, 2) + pow(ry - oy, 2));
  return dist;
}

struct Vector2 next_point(struct World *world, int mapid, double ra, double ox, double oy) {
  struct Vector2 next;
  next.x = 0;
  next.y = 0;
  double vx = cos(ra);
  double vy = -sin(ra);
  ox += vx * 0.0001;
  oy += vy * 0.0001;
  int nx = ox;
  int ny = oy;
  //printf("ra: %f\n", ra);
  //printf("vx: %f vy: %f\n", vx, vy);
  if (fabs(vx) < 0.001 || fabs(vy) < 0.001) {
    if (fabs(vx) < 0.001) {
      next.x = ox;
      if (vy > 0) {
        next.y = ny + 1;
      }
      else {
        next.y = ny;
      }
    }
    else {
      next.y = oy;
      if (vx > 0) {
        next.x = nx + 1;
      }
      else {
        next.x = nx;
      }
    }
    return next;
  }
  if (vx > 0) {
    nx++;
  }
  if (vy > 0) {
    ny++;
  }
  double dx = fabs(nx - ox);
  double dy = fabs(ny - oy);
  double tx = fabs(dx / vx);
  double ty = fabs(dy / vy);
  if (tx > ty) {
    next.x = ox + vx * ty;
    next.y = ny;
  }
  else {
    next.x = nx;
    next.y = oy + vy * tx;
  }
  return next;
}

struct HitData hit(struct World *world, int mapid, double rx, double ry, double ra) {
  double dx1 = fabs(rx - (int) rx);
  double dx2 = fabs((int) rx + 1 - rx);
  int x = (int) rx;
  bool xi = false;
  if (dx1 < dx2) {
    if (dx1 < 0.01) {
      //intersection
      xi = true;
    }
  }
  else {
    if (dx2 < 0.01) {
      //intersection
      x++;
      xi = true;
    }
  }
  double dy1 = fabs(ry - (int) ry);
  double dy2 = fabs((int) ry + 1 - ry);
  int y = (int) ry;
  bool yi = false;
  if (dy1 < dy2) {
    if (dy1 < 0.01) {
      yi = true;
    }
  }
  else {
    if (dy2 < 0.01) {
      y++;
      yi = true;
    }
  }
  enum Block block = 0;
  //printf("%d %d\n", x, y);
  //printf("\n");
  //printf("coords: %f %f\n", rx, ry);
  //printf("dx: %f %f\n", dx1, dx2);
  //printf("dy: %f %f\n", dy1, dy2);
  //printf("intersections: %d %d\n", xi, yi);
  struct HitData hitData = {.pixel = 0};
  int data = 0;
  if (xi && !yi) {
    hitData.side = VERTICAL;
    hitData.pixel = dy1 * 128;
    if (world->maps[mapid].tiles[y][x] != AIR) {
      block = world->maps[mapid].tiles[y][x];
      data = world->maps[mapid].data[y][x];
    }
    if (world->maps[mapid].tiles[y][x-1] != AIR) {
      block = world->maps[mapid].tiles[y][x-1];
      data = world->maps[mapid].data[y][x-1];
    }
    if (cos(ra) < 0) {
      hitData.pixel = 128 - hitData.pixel;
    }
  }
  else if (yi && !xi) {
    hitData.side = HORIZONTAL;
    hitData.pixel = dx1 * 128;
    if (world->maps[mapid].tiles[y][x] != AIR) {
      block = world->maps[mapid].tiles[y][x];
      data = world->maps[mapid].data[y][x];
    }
    if (world->maps[mapid].tiles[y-1][x] != AIR) {
      block = world->maps[mapid].tiles[y-1][x];
      data = world->maps[mapid].data[y-1][x];
    }
    if (sin(ra) < 0) {
      hitData.pixel = 128 - hitData.pixel;
    }
  }
  else if (xi && yi) {
    hitData.side = ALL;
    if (world->maps[mapid].tiles[y][x] != AIR) {
      block = world->maps[mapid].tiles[y][x];
      data = world->maps[mapid].data[y][x];
    }
    if (world->maps[mapid].tiles[y-1][x] != AIR) {
      block = world->maps[mapid].tiles[y-1][x];
      data = world->maps[mapid].data[y-1][x];
    }
    if (world->maps[mapid].tiles[y][x-1] != AIR) {
      block = world->maps[mapid].tiles[y][x-1];
      data = world->maps[mapid].data[y][x-1];
    }
    if (world->maps[mapid].tiles[y-1][x-1] != AIR) {
      block = world->maps[mapid].tiles[y-1][x-1];
      data = world->maps[mapid].data[y-1][x-1];
    }
  }
  hitData.block = block;
  hitData.data = data;
  return hitData;
}



