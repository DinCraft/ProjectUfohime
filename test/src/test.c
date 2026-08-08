#include <math.h>
#include <test.h>
#include "stdio.h"

void test_int(int actual, int expected, int *id) {
  if (actual != expected) {
    printf("id: %d\n", *id);
    printf("actual: %d != expected: %d\n", actual, expected);
  }
  (*id)++;
}

void test_double(double actual, double expected, int *id) {
  if (fabs(actual - expected) > 0.001) {
    printf("id: %d\n", *id);
    printf("actual: %f != expected: %f\n", actual, expected);
  }
  (*id)++;
}

void test_Vector2(struct Vector2 actual, struct Vector2 expected, int *id) {
  if ((fabs(actual.x - expected.x) > 0.001) || (fabs(actual.y - expected.y) > 0.001)) {
    printf("id: %d\n", *id);
    printf("actual:\n");
    printf("x: %f, y: %f\n", actual.x, actual.y);
    printf("expected:\n");
    printf("x: %f, y: %f\n", expected.x, expected.y);
  }
  (*id)++;
}
