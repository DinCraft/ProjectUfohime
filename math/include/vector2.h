#ifndef VECTOR2_H
#define VECTOR2_H

struct Vector2
{
  double x;
  double y;
};

struct Vector2i
{
  int x;
  int y;
};

void Vector2_norm(struct Vector2 *vector);

double Vector2_angle(struct Vector2 vector);

struct Vector2 *Vector2_copy(struct Vector2 *vector);

void Vector2_copy_to(struct Vector2 *from_vector, struct Vector2 *to_vector);

double Vector2_length(struct Vector2 *vector);

void Vector2_add(struct Vector2 *vector1, struct Vector2 *vector2);

void Vector2_multiply_by_value(struct Vector2 *vector, double value);

void Vector2_rotate(struct Vector2 *vector, double angle);

void Vector2_print(struct Vector2 *vector);

struct Vector2 to_camera_coordinate_system(struct Vector2 camera, double angle, struct Vector2 object);

#endif
