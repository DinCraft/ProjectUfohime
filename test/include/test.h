#ifndef TEST_H
#define TEST_H

#include <vector2.h>

void test_double(double actual, double expected, int *id);

void test_int(int actual, int expected, int *id);

void test_Vector2(struct Vector2 actual, struct Vector2 expected, int *id);

#endif //TEST_H
