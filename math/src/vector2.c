#include <vector2.h>
#include "stdlib.h"
#include "stdio.h"
#include <math.h>

void Vector2_norm(struct Vector2 *vector)
{
    double length = Vector2_length(vector);
    if (length == 0)
    {
        return;
    }
    vector->x /= length;
    vector->y /= length;
}

double Vector2_angle(struct Vector2 vector) {
  return atan2(-vector.y, vector.x);
}

struct Vector2 *Vector2_copy(struct Vector2 *vector)
{
    struct Vector2 *copy = malloc(sizeof(struct Vector2));
    copy->x = vector->x;
    copy->y = vector->y;
    return copy;
}

void Vector2_copy_to(struct Vector2 *from_vector, struct Vector2 *to_vector)
{
    to_vector->x = from_vector->x;
    to_vector->y = from_vector->y;
}

double Vector2_length(struct Vector2 *vector)
{
    return sqrt(pow(vector->x, 2) + pow(vector->y, 2));
}

void Vector2_add(struct Vector2 *vector1, struct Vector2 *vector2)
{
    vector1->x += vector2->x;
    vector1->y += vector2->y;
}

void Vector2_multiply_by_value(struct Vector2 *vector, double value)
{
    vector->x *= value;
    vector->y *= value;
}

void Vector2_rotate(struct Vector2 *vector, double angle)
{
  double a = atan2(vector->y, vector->x);
  double length = Vector2_length(vector);
  a += angle;
  vector->x = cos(a) * length;
  vector->y = sin(a) * length;
}

void Vector2_print(struct Vector2 *vector)
{
    printf("%f %f\n", vector->x, vector->y);
}

struct Vector2 to_camera_coordinate_system(struct Vector2 camera, double angle, struct Vector2 object) {
  struct Vector2 object_in_camera = {
    .x = object.x - camera.x,
    .y = object.y - camera.y
  };
  Vector2_rotate(&object_in_camera, angle);
  return object_in_camera;
}


