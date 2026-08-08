#include "graph.h"
#include "map.h"
#include "vector2.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <world.h>

bool can_move(struct World *world, struct Vector2 *position, int *_mapid, struct Vector2 v) {
  struct Vector2 nextPos = {
    .x = position->x + v.x * 2,
    .y = position->y + v.y * 2
  };
  int tile = world->maps[*_mapid].tiles[(int)nextPos.y][(int)nextPos.x];
  if (tile != 0) {
    if (tile == PORTAL) {
      int x, y, mapid;
      int data = world->maps[*_mapid].data[(int)nextPos.y][(int)nextPos.x];
      get_portal_data(data, &mapid, &x, &y);
      printf("mapid = %d\n", mapid);
      (*_mapid) = mapid;
      position->x = x;
      position->y = y;
      return true;
    }
    return false;
  }
  return true;
}

struct World generate_world(struct Graph *graph) {
  int verticies = graph->n;
  int edges = edges_count(verticies);
  struct Map *maps = malloc(sizeof(struct Map) * (verticies + edges));
  int sum = sum_of_n(verticies - 2);
  int *array = malloc(sizeof(int) * sum);
  int edgesToPlace = edges_to_place(verticies);
  //printf("edgesToPlace = %d\n", edgesToPlace);
  // selecting places for edges
  int *edges_array = malloc(sizeof(int) * edges);
  place_elements(array, sum, edgesToPlace);
  fill_matrix(graph, sum, array);
  {
    int ind = 0;
    for (int i = 0; i < verticies - 1; i++) {
      edges_array[ind] = graph->doors[i][i + 1];
      int result;
      f2to1(graph->n, 1, i, i + 1, &result);
      edges_array[ind] = result;
      ind++;
    }
    for (int k = 0; k < sum; k++) {
      int e = array[k];
      if (e != -1) {
        int i, j;
        int result;
        f1to2(graph->n, 2, k, &i, &j);
        f2to1(graph->n, 1, i, j, &result);
        edges_array[ind] = result;
        ind++;
      }
    }
  }
  for (int i = 0; i < verticies; i++) {
    generate_vertex(&maps[i]);
  }
  for (int i = 0; i < verticies- 1; i++) {
    for (int j = i + 1; j < verticies; j++) {
      int door_id = graph->doors[i][j];
      if (door_id != -1) {
        int eid, e;
        f2to1(graph->n, 1, i, j, &e);
        for (int k = 0; k < edges; k++) {
          if (edges_array[k] == e) {
            eid = k;
            break;
          }
        }
        int door2_id = graph->doors[j][i];
        generate_edge(&maps[verticies + eid], door_id, door2_id, i, j, graph->weights[i][j]);
        int px, py, px2, py2;
        int weight = graph->weights[i][j];
        int length = (weight * 10) - 2;
        if (door_id == 0 || door_id == 1 || door_id == 4 || door_id == 5) {
          if (door_id == 0 || door_id == 1) {
            px = 8;
            py = length;
            px2 = 8;
            py2 = 1;
          }
          else {
            px = 8;
            py = 1;
            px2 = 8;
            py2 = length;
          }
        }
        else {
          if (door_id == 2 || door_id == 3) {
            px = 1;
            py = 8;
            px2 = length;
            py2 = 8;
          }
          else {
            px = length;
            py = 8;
            px2 = 1;
            py2 = 8;
          }
        }
        int portal_data = create_portal_data(verticies + eid, px, py);
        set_vertex_portal(&maps[i], door_id, portal_data, j);
        int portal2_data = create_portal_data(verticies + eid, px2, py2);
        set_vertex_portal(&maps[j], door2_id, portal2_data, i);
      }
    }
  }
  graph->edges_array = edges_array;
  //free(edges_array);
  struct World world = {
    .maps = maps
  };
  return world;
}

struct Vector2 Enemy_update_velocity(struct World *world, struct Graph *graph) {
  struct Enemy *enemy = &world->enemy;
  struct Player *player = &world->player;
  struct Vector2 result;
  if (enemy->mapid == player->mapid) {
    struct Vector2 epos = enemy->position;
    struct Vector2 ppos = player->position;
    Vector2_multiply_by_value(&epos, -1);
    Vector2_add(&epos, &ppos);
    Vector2_norm(&epos);
    result = epos;
  }
  else {
    if (enemy->mapid < graph->n && player->mapid < graph->n) {
      // enemy and player are in different verticies
      int ev = enemy->mapid;
      int pv = player->mapid;
      int *dist = malloc(sizeof(int) * graph->n);
      int *parent = malloc(sizeof(int) * graph->n);
      dijkstra(graph, ev, dist, parent);
      int v = pv;
      while (parent[v] != ev) {
        v = parent[v];
      }
      // v is next vertex
      int door = graph->doors[ev][v];
      struct Vector2 door_pos = get_door_coordinate(door);
      Vector2_multiply_by_value(&door_pos, -1);
      Vector2_add(&door_pos, &enemy->position);
      Vector2_norm(&door_pos);
      Vector2_multiply_by_value(&door_pos, -1);
      result = door_pos;
    }
    else if (enemy->mapid < graph->n && player->mapid >= graph->n) {
      // enemy is in vertex and player is in edge
      int i, j;
      int eid = player->mapid - graph->n;
      f1to2(graph->n, 1, graph->edges_array[eid], &i, &j);
      //printf("i = %d, j = %d\n", i, j);
      int ev = enemy->mapid;
      int door;
      if (ev == i || ev == j) {
        // player is in adjacment edge.
        // move to the corresponding door
        if (ev == i) {
          door = graph->doors[ev][j];
        }
        else {
          door = graph->doors[ev][i];
        }
      }
      else {
        int *dist = malloc(sizeof(int) * graph->n);
        int *parent = malloc(sizeof(int) * graph->n);
        dijkstra(graph, ev, dist, parent);
        int pv;
        if (dist[i] < dist[j]) {
          pv = i;
        }
        else {
          pv = j;
        }
        int v = pv;
        while (parent[v] != ev) {
          v = parent[v];
        }
        door = graph->doors[ev][v];
      }
      struct Vector2 door_pos = get_door_coordinate(door);
      Vector2_multiply_by_value(&door_pos, -1);
      Vector2_add(&door_pos, &enemy->position);
      Vector2_norm(&door_pos);
      Vector2_multiply_by_value(&door_pos, -1);
      result = door_pos;
      //printf("2) door = %d\n", door);
    }
    else if (enemy->mapid >= graph->n && player->mapid < graph->n) {
      // enemy is in edge and player is in vertex
      int door;
      int i, j;
      int eid = enemy->mapid - graph->n;
      int pv = player->mapid;
      f1to2(graph->n, 1, graph->edges_array[eid], &i, &j);
      // player is in adjacment vertex.
      // move to the corresponding door
      if (pv == i || pv == j) {
        // first index for enemy and second for player
        if (pv == i) {
          door = graph->doors[j][i];
        }
        else {
          door = graph->doors[i][j];
        }
      }
      else {
        int *i_dist = malloc(sizeof(int) * graph->n);
        int *i_parent = malloc(sizeof(int) * graph->n);
        dijkstra(graph, i, i_dist, i_parent);
        int id = i_dist[pv];
        int iv = pv;
        while (i_parent[iv] != i) {
          iv = i_parent[iv];
        }
        int *j_dist = malloc(sizeof(int) * graph->n);
        int *j_parent = malloc(sizeof(int) * graph->n);
        dijkstra(graph, j, j_dist, j_parent);
        int jd = j_dist[pv];
        int jv = pv;
        while (j_parent[jv] != j) {
          jv = j_parent[jv];
        }
        if (id > jd) {
          door = graph->doors[i][j];
        }
        else {
          door = graph->doors[j][i];
        }
      }
      enum Direction dir = get_direction(door);
      result = get_velocity_by_direction(dir);
      //print_direction(dir);printf("\n");
    }
    else {
      // enemy and player are in edges
      int door;
      int pi, pj;
      int ei, ej;
      int eeid = enemy->mapid - graph->n;
      int peid = player->mapid - graph->n;
      f1to2(graph->n, 1, graph->edges_array[peid], &pi, &pj);
      f1to2(graph->n, 1, graph->edges_array[eeid], &ei, &ej);
      //printf("ei = %d, ej = %d, pi = %d, pj = %d\n", ei, ej, pi, pj);
      if (pi == ei || pi == ej) {
        if (pi == ei) {
          door = graph->doors[ej][ei];
        }
        else {
          door = graph->doors[ei][ej];
        }
      }
      else if (pj == ei || pj == ej) {
        if (pj == ei) {
          door = graph->doors[ej][ei];
        }
        else {
          door = graph->doors[ei][ej];
        }
      }
      else {
        int v = find_closest_vertex(graph, ei, ej, pi, pj);
        //printf("v = %d\n", v);
        //printf("ei = %d; ej = %d\n", ei, ej);
        if (v == ei) {
          door = graph->doors[ej][ei];
        }
        else {
          door = graph->doors[ei][ej];
        }
      }
      enum Direction dir = get_direction(door);
      result = get_velocity_by_direction(dir);
      //print_direction(dir);printf("\n");
    }
  }
  Vector2_multiply_by_value(&result, 0.22);
  return result;
}

struct Vector2 get_door_coordinate(int door) {
  struct Vector2 vector;
  if (door == 0) {
    vector.x = 6;
    vector.y = -1;
  }
  else if (door == 1) {
    vector.x = 10;
    vector.y = -1;
  }
  else if (door == 2) {
    vector.x = 16;
    vector.y = 6;
  }
  else if (door == 3) {
    vector.x = 16;
    vector.y = 10;
  }
  else if (door == 4) {
    vector.x = 10;
    vector.y = 16;
  }
  else if (door == 5) {
    vector.x = 6;
    vector.y = 16;
  }
  else if (door == 6) {
    vector.x = -1;
    vector.y = 10;
  }
  else if (door == 7) {
    vector.x = -1;
    vector.y = 6;
  }
  return vector;
}

int find_closest_vertex(struct Graph *graph, int ei, int ej, int pi, int pj) {
  int *i_dist = malloc(sizeof(int) * graph->n);
  int *i_parent = malloc(sizeof(int) * graph->n);
  dijkstra(graph, ei, i_dist, i_parent);
  int mi = 100;
  if (i_dist[pi] < i_dist[pj]) {
    mi = i_dist[pi];
  }
  else {
    mi = i_dist[pj];
  }
  int *j_dist = malloc(sizeof(int) * graph->n);
  int *j_parent = malloc(sizeof(int) * graph->n);
  dijkstra(graph, ej, j_dist, j_parent);
  int mj = 100;
  if (j_dist[pi] < i_dist[pj]) {
    mj = j_dist[pi];
  }
  else {
    mj = j_dist[pj];
  }

  free(i_dist);
  free(i_parent);
  free(j_dist);
  free(j_parent);
  if (mi < mj) {
    return ei;
  }
  else {
    return ej;
  }
}

struct Vector2 get_velocity_by_direction(enum Direction dir) {
  struct Vector2 vel;
  if (dir == UP) {
    vel.x = 0;
    vel.y = -1;
  }
  else if (dir == DOWN) {
    vel.x = 0;
    vel.y = 1;
  }
  else if (dir == LEFT) {
    vel.x = -1;
    vel.y = 0;
  }
  else if (dir == RIGHT) {
    vel.x = 1;
    vel.y = 0;
  }
  return vel;
}

enum Direction get_direction(int door) {
  if (door == 0 || door == 1) {
    return UP;
  }
  else if (door == 2 || door == 3) {
    return RIGHT;
  }
  else if (door == 4 || door == 5) {
    return DOWN;
  }
  else {
    return LEFT;
  }
}

void Enemy_update(struct World *world, struct Graph *graph) {
  
  struct Enemy *enemy = &world->enemy;
  enemy->velocity = Enemy_update_velocity(world, graph);
  struct Vector2 vx = {.x = enemy->velocity.x, .y = 0};
  struct Vector2 vy = {.x = 0, .y = enemy->velocity.y};
  bool move_x = can_move(world, &enemy->position, &enemy->mapid, vx);
  bool move_y = can_move(world, &enemy->position, &enemy->mapid, vy);
  if (!move_x) {
    enemy->velocity.x = 0;
  }
  if (!move_y) {
    enemy->velocity.y = 0;
  }
  Vector2_add(&enemy->position, &enemy->velocity);
}

void Player_update(struct World *world, const unsigned char* keys, int mdx)
{
  struct Player *player = &world->player;
  Player_input(player, keys, mdx);
	Vector2_norm(&player->velocity);
	Vector2_rotate(&player->velocity, player->dir - M_PI / 2.f);
	Vector2_multiply_by_value(&player->velocity, 0.2);
  struct Vector2 vx = {.x = player->velocity.x, .y = 0};
  struct Vector2 vy = {.x = 0, .y = player->velocity.y};
  bool move_x = can_move(world, &player->position, &player->mapid, vx);
  bool move_y = can_move(world, &player->position, &player->mapid, vy);
  if (!move_x) {
    player->velocity.x = 0;
  }
  if (!move_y) {
    player->velocity.y = 0;
  }
  Vector2_add(&player->position, &player->velocity);
	if (player->dir > 2 * M_PI) {
		player->dir -= 2 * M_PI;
	}
	if (player->dir < 0) {
		player->dir += 2 * M_PI;
	}
	// printf("angle: %f\n", player->dir);
	//Vector2_print(&player->position);
}
