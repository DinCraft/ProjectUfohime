#include <map.h>
#include <stdio.h>

int create_portal_data(int out_mapid, int x, int y) {
  int portal_data = 0;
  set_portal_digit(&portal_data, 10);
  portal_data += (out_mapid << 16);
  portal_data += (x << 8);
  portal_data += y;
  return portal_data;
}

void print_direction(enum Direction dir) {
  if (dir == LEFT) printf("LEFT");
  if (dir == RIGHT) printf("RIGHT");
  if (dir == DOWN) printf("DOWN");
  if (dir == UP) printf("UP");
}

void get_portal_data(int portal_data, int *out_mapid, int *x, int *y) {
  *out_mapid = (portal_data & 0x00FF0000) >> 16;
  *x = (portal_data & 0x0000FF00) >> 8;
  *y = portal_data & 0x000000FF;
}

void set_portal_digit(int *portal_data, int digit) {
  (*portal_data) &= 0x00FFFFFF;
  (*portal_data) += (digit << 24);
}

int get_portal_digit(int portal_data) {
  return (portal_data & 0xFF000000) >> 24;
}

void generate_vertex(struct Map *map) {
  for (int y = 0; y < 32; y++) {
    for (int x = 0; x < 32; x++) {
      map->tiles[y][x] = 0;
    }
  }
  for (int y = 0; y < 16; y++) {
    map->tiles[y][0] = 1;
    map->tiles[y][15] = 1;
  }
  for (int x = 0; x < 16; x++) {
    map->tiles[0][x] = 1;
    map->tiles[15][x] = 1;
  }
}

void set_vertex_portal(struct Map *map, int door_id, int portal_data, int adjVertex) {
  int x1, x2, y1, y2;
  if (door_id == 0) {
    y1 = 0;
    y2 = 0;
    x1 = 5;
    x2 = 6;
  }
  else if (door_id == 1) {
    y1 = 0;
    y2 = 0;
    x1 = 9;
    x2 = 10;
  }
  else if (door_id == 4) {
    y1 = 15;
    y2 = 15;
    x1 = 10;
    x2 = 9;
  }
  else if (door_id == 5) {
    y1 = 15;
    y2 = 15;
    x1 = 6;
    x2 = 5;
  }
  else if (door_id == 2) {
    y1 = 5;
    y2 = 6;
    x1 = 15;
    x2 = 15;
  }
  else if (door_id == 3) {
    y1 = 9;
    y2 = 10;
    x1 = 15;
    x2 = 15;
  }
  else if (door_id == 6) {
    y1 = 10;
    y2 = 9;
    x1 = 0;
    x2 = 0;
  }
  else if (door_id == 7) {
    y1 = 6;
    y2 = 5;
    x1 = 0;
    x2 = 0;
  }
  map->tiles[y1][x1] = PORTAL;
  map->tiles[y2][x2] = PORTAL;
  set_portal_digit(&portal_data, adjVertex / 10);
  map->data[y1][x1] = portal_data;
  set_portal_digit(&portal_data, adjVertex % 10);
  map->data[y2][x2] = portal_data;
}

void generate_edge(struct Map *map, int di, int dj, int i, int j, int weight) {
  for (int y = 0; y < 32; y++) {
    for (int x = 0; x < 32; x++) {
      map->tiles[y][x] = 0;
    }
  }
  int edge_length = weight * 10;
  bool vertical = false;
  switch (di) {
    case 0:
    case 1:
    case 4:
    case 5:
      vertical = true;
      break;
    default:
      break;
  }
  //px = 1;
  //py = 8;
  //px2 = 14;
  if (vertical) {
    for (int y = 0; y < edge_length; y++) {
      map->tiles[y][6] = WALL;
      map->tiles[y][9] = WALL;
    }
    for (int x = 7; x <= 8; x++) {
      map->tiles[0][x] = PORTAL;
      map->tiles[edge_length - 1][x] = PORTAL;
    }
    int out_mapid = i;
    if (di == 0 || di == 1) {
      out_mapid = j;
    }
    int portal_top = create_portal_data(out_mapid, 8, 14);
    map->data[0][7] = portal_top;
    map->data[0][8] = portal_top;
    if (out_mapid == i) {
      out_mapid = j;
    }
    else {
      out_mapid = i;
    }
    int portal_bottom = create_portal_data(out_mapid, 8, 1);
    map->data[edge_length - 1][7] = portal_bottom;
    map->data[edge_length - 1][8] = portal_bottom;
  }
  else {
    for (int x = 0; x < edge_length; x++) {
      map->tiles[6][x] = WALL;
      map->tiles[9][x] = WALL;
    }
    for (int y = 7; y <= 8; y++) {
      map->tiles[y][0] = PORTAL;
      map->tiles[y][edge_length - 1] = PORTAL;
    }
    int out_mapid = j;
    if (di == 2 || di == 3) {
      out_mapid = i;
    }
    int portal_left = create_portal_data(out_mapid, 14, 8);
    map->data[7][0] = portal_left;
    map->data[8][0] = portal_left;
    if (out_mapid == i) {
      out_mapid = j;
    }
    else {
      out_mapid = i;
    }
    int portal_right = create_portal_data(out_mapid, 1, 8);
    map->data[7][edge_length - 1] = portal_right;
    map->data[8][edge_length - 1] = portal_right;
  }
}

void generate_edge_vertical(struct Map *map, int v_top, int v_bottom, int portal_top, int portal_bottom) {
  //generate_edge(map);
  for (int y = 0; y < 16; y++) {
    map->tiles[y][6] = WALL;
    map->tiles[y][9] = WALL;
  }
  for (int x = 7; x <= 8; x++) {
    map->tiles[0][x] = PORTAL;
    map->tiles[15][x] = PORTAL;
  }
  map->data[0][7] = portal_top;
  map->data[0][8] = portal_top;
  map->data[15][7] = portal_bottom;
  map->data[15][8] = portal_bottom;
}

void generate_edge_horizontal(struct Map *map, int v_left, int v_right, int portal_left, int portal_right) {
  //generate_edge(map);
  for (int x = 0; x < 16; x++) {
    map->tiles[6][x] = WALL;
    map->tiles[9][x] = WALL;
  }
  for (int y = 7; y <= 8; y++) {
    map->tiles[y][0] = PORTAL;
    map->tiles[y][15] = PORTAL;
  }
  map->data[7][0] = portal_left;
  map->data[8][0] = portal_left;
  map->data[7][15] = portal_right;
  map->data[8][15] = portal_right;
}
