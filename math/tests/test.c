#include "vector2.h"
#include <line.h>
#include <stdio.h>
#include <test.h>
#include <math.h>

void t_to_camera_coordinate_system();

int main(int argc, char *argv[])
{
  t_to_camera_coordinate_system();
  return 0;
}

void t_to_camera_coordinate_system() {
  printf("to_camera_coordinate_system\n");
  int id = 0;
{
  double angle = 0;
  struct Vector2 camera = {
    .x = 0,
    .y = 0
  };
  struct Vector2 object = {
    .x = 3,
    .y = 0
  };
  struct Vector2 real = 
    to_camera_coordinate_system(camera, angle, object);
  struct Vector2 expected = {
    .x = 3,
    .y = 0
  };
  test_Vector2(real, expected, &id);
}
{
  double angle = 0;
  struct Vector2 camera = {
    .x = 1,
    .y = 0
  };
  struct Vector2 object = {
    .x = 3,
    .y = 0
  };
  struct Vector2 real = 
    to_camera_coordinate_system(camera, angle, object);
  struct Vector2 expected = {
    .x = 2,
    .y = 0
  };
  test_Vector2(real, expected, &id);
}
{
  double angle = M_PI_4;
  struct Vector2 camera = {
    .x = 0,
    .y = 0
  };
  struct Vector2 object = {
    .x = 1,
    .y = -1
  };
  struct Vector2 real = 
    to_camera_coordinate_system(camera, angle, object);
  struct Vector2 expected = {
    .x = sqrt(2.f),
    .y = 0
  };
  test_Vector2(real, expected, &id);
}
{
  double angle = -M_PI_4;
  struct Vector2 camera = {
    .x = 1,
    .y = 0
  };
  struct Vector2 object = {
    .x = 2,
    .y = 1
  };
  struct Vector2 real = 
    to_camera_coordinate_system(camera, angle, object);
  struct Vector2 expected = {
    .x = sqrt(2.f),
    .y = 0
  };
  test_Vector2(real, expected, &id);
}
{
  double angle = -M_PI_4;
  struct Vector2 camera = {
    .x = 1,
    .y = 0
  };
  struct Vector2 object = {
    .x = 3,
    .y = 0
  };
  struct Vector2 real = 
    to_camera_coordinate_system(camera, angle, object);
  struct Vector2 expected = {
    .x = sqrt(2.f),
    .y = -sqrt(2.f)
  };
  test_Vector2(real, expected, &id);
}
}
