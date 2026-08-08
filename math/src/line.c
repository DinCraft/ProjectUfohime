#include <line.h>
#include <vector2.h>

struct Line get_line(struct Vector2 p1, struct Vector2 p2) {
  struct Line line = {.p1 = p1, .p2 = p2};
  return line;
}

struct Vector2 intersection(struct Line l1, struct Line l2) {
  struct Vector2 intersection_pt;
  double A = l1.p2.x - l1.p1.x;
  double B = l2.p2.x - l2.p1.x;
  double C = l2.p1.x - l1.p1.x;
  double D = l1.p2.y - l1.p1.y;
  double E = l2.p2.y - l2.p1.y;
  double F = l2.p1.y - l1.p1.y;
  double t2 = (F*A/ D - C) / B;
  double t1 = (C*D/ A - F) / E;
  t2 = (A*F - D*C) / (D*B - A*E);
  intersection_pt.x = l2.p1.x + B * t2;
  intersection_pt.y = l2.p1.y + E * t2;
  return intersection_pt;
}
