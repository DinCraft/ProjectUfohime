#include <raycaster.h>
#include <stdio.h>
#include <test.h>
#include <math.h>

void t_next_point();

void t_hit();

void before_t_hit(struct Map *map);

int main(int argc, char *argv[])
{
  t_next_point();
  t_hit();
  return 0;
}

void before_t_hit(struct Map *map) {
  for (int y = 0; y < 16; y++) {
    for (int x = 0; x < 16; x++) {
      map->data[y][x] = 0;
    }
  }
}

void t_hit() {
  printf("hit\n");
  int id = 0;
  struct Map map;
{
  before_t_hit(&map);
  map.data[0][1] = 1;
  double rx = 1;
  double ry = 0.5;
  struct HitData hit_data = hit(&map, rx, ry);
  test_int(hit_data.block, 1, &id);
}
{
  before_t_hit(&map);
  double rx = 1;
  double ry = 0.5;
  struct HitData hit_data = hit(&map, rx, ry);
  test_int(hit_data.block, 0, &id);
}
{
  before_t_hit(&map);
  map.data[0][1] = 1;
  double rx = 1.0001;
  double ry = 1;
  struct HitData hit_data = hit(&map, rx, ry);
  test_int(hit_data.block, 1, &id);
}
{
  before_t_hit(&map);
  map.data[0][1] = 1;
  double rx = 0.9999;
  double ry = 1;
  struct HitData hit_data = hit(&map, rx, ry);
  test_int(hit_data.block, 1, &id);
}
{
  before_t_hit(&map);
  map.data[0][1] = 1;
  double rx = 0.5;
  double ry = 0.5;
  struct HitData hit_data = hit(&map, rx, ry);
  test_int(hit_data.block, 0, &id);
}
}

void t_next_point() {
  printf("next_point\n");
  int id = 0;
  struct Map map;
{
  // 0
  double ra = 0;
  double ox = 0.5;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 1, .y = 0.5};
  test_Vector2(next, exp, &id);
}
{
  double ra = -M_PI_2;
  double ox = 0.5;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 0.5, .y = 1};
  test_Vector2(next, exp, &id);
}
{
  double ra = -0.463648;
  double ox = 0.5;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 1, .y = 0.75};
  test_Vector2(next, exp, &id);
  ox = next.x;
  oy = next.y;
  next = next_point(&map, ra, ox, oy);
  exp.x = 1.5;
  exp.y = 1;
  test_Vector2(next, exp, &id);
}
{
  double ra = -M_PI_4;
  double ox = 0.5;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 1, .y = 1};
  test_Vector2(next, exp, &id);
}
{
  double ra = -M_PI_4;
  double ox = 0.5;
  double oy = 0.75;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 0.75, .y = 1};
  test_Vector2(next, exp, &id);
}
{
  //5
  double ra = -M_PI_4;
  double ox = 1;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 1.5, .y = 1};
  test_Vector2(next, exp, &id);
}
{
  double ra = -3.f * M_PI_4;
  double ox = 1;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 0.5, .y = 1};
  test_Vector2(next, exp, &id);
}
{
  double ra = -3.f * M_PI_4;
  double ox = 0.5;
  double oy = 0.5;
  struct Vector2 next = next_point(&map, ra, ox, oy);
  struct Vector2 exp = {.x = 0, .y = 1};
  test_Vector2(next, exp, &id);
}
}
