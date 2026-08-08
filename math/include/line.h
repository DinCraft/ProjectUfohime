#ifndef LINE_H
#define LINE_H

#include <vector2.h>

struct Line
{
  struct Vector2 p1;
  struct Vector2 p2;
};

struct Line get_line(struct Vector2 p1, struct Vector2 p2);

struct Vector2 intersection(struct Line l1, struct Line l2);

#endif //LINE_H
