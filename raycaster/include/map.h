#ifndef MAP_H
#define MAP_H

#include <stdbool.h>

enum Block {
  AIR, WALL, PORTAL
};

enum Direction {
  UP, RIGHT, DOWN, LEFT
};

struct Map {
  enum Block tiles[32][32];
  int data[32][32];
};

void print_direction(enum Direction dir);

int create_portal_data(int out_mapid, int x, int y);

void set_portal_digit(int *portal_data, int digit);

void get_portal_data(int portal_data, int *out_mapid, int *x, int *y);

void generate_vertex(struct Map *map);

void generate_edge(struct Map *map, int di, int dj, int i, int j, int weight);

void generate_edge_vertical(struct Map *map, int v_top, int v_bottom, int portal_top, int portal_bottom);

void generate_edge_horizontal(struct Map *map, int v_left, int v_right, int portal_left, int portal_right);

void set_vertex_portal(struct Map *map, int door_id, int portal_data, int adjVertex);

int get_portal_digit(int portal_data);

#endif //MAP_H
