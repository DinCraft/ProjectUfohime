#ifndef WORLD_H
#define WORLD_H

#include <enemy.h>
#include <player.h>
#include <map.h>
#include <graph.h>

struct World {
  struct Map *maps;
  struct Player player;
  struct Enemy enemy;
};

struct World generate_world(struct Graph *graph);

enum Direction get_direction(int door);

struct Vector2 get_velocity_by_direction(enum Direction dir);

struct Vector2 get_door_coordinate(int door);

int find_closest_vertex(struct Graph *graph, int ei, int ej, int pi, int pj);

void Player_update(struct World *world, const unsigned char* keys, int mdx);

void Enemy_update(struct World *world, struct Graph *graph);

struct Vector2 Enemy_update_velocity(struct World *world, struct Graph *graph);

bool can_move(struct World *world, struct Vector2 *position, int *mapid, struct Vector2 v);

#endif //WORLD_H
