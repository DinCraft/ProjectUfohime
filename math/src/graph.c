#include "map.h"
#include <graph.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct World;

struct Graph init_graph(int _n) {
  int n = _n;
  int **doors = malloc(sizeof(int*) * n);
  int **weights = malloc(sizeof(int*) * n);
  for (int i = 0; i < n; i++) {
    doors[i] = malloc(sizeof(int) * n);
    weights[i] = malloc(sizeof(int) * n);
    for (int j = 0; j < n; j++) {
      doors[i][j] = -1;
      weights[i][j] = 0;
    }
  }
  struct Graph g = {
    .n = n,
    .doors = doors,
    .weights = weights
  };
  return g;
}

void print_graph_doors(struct Graph *graph) {
  for (int i = 0; i < graph->n; i++) {
    for (int j = 0; j < graph->n; j++) {
      printf("%4d ", graph->doors[i][j]);
    }
    printf("\n");
  }
}

void print_graph(struct Graph *graph) {
  for (int i = 0; i < graph->n; i++) {
    for (int j = 0; j < graph->n; j++) {
      printf("%4d ", graph->weights[i][j]);
    }
    printf("\n");
  }
}

void f2to1(int n, int offset, int i, int j, int *result) {
  int d = j - i;
  int ind = 0;
  for (int k = 0; k < i; k++) {
    ind += n - k - offset;
  }
  *result = ind + d - offset;
}

void f1to2(int n, int offset, int a, int *i, int *j) {
  int ind = a;
  for (int k = 0; k < n; k++) {
    int d = n - k - offset;
    if (ind >= d) {
      ind -= d;
    }
    else {
      *i = k;
      break;
    }
  }
  *j = ind + (*i) + offset;
}

int get_allowed_positions(struct Graph *graph, int _i, int _j, int *allowed) {
  for (int i = 0; i < 8; i++) allowed[i] = -1;
  int ind = 0;
  for (int k = 0; k < 8; k++) {
    bool k_allowed = true;
    for (int i = 0; i < graph->n; i++) {
      if (graph->doors[i][_j] == k) k_allowed = false;
    }
    for (int j = 0; j < graph->n; j++) {
      if (graph->doors[_i][j] == k) k_allowed = false;
    }
    if (k_allowed) {
      allowed[ind] = k;
      ind++;
    }
  }
  return ind;
}

void dijkstra(struct Graph *graph, int v, int *dist, int *parent) {
  int n = graph->n;
  int **weights = graph->weights;
  bool isDistNull = false;
  if (dist == NULL) {
    isDistNull = true;
    dist = malloc(sizeof(int) * n);
  }
  int *visited = malloc(sizeof(int) * n);
  bool isParentNull = false;
  if (parent == NULL) {
    isParentNull = true;
    parent = malloc(sizeof(int) * n);
  }
  for (int i = 0; i < n; i++) {
    dist[i] = 100;
    visited[i] = 0;
    parent[i] = -1;
  }
  int current = v;
  dist[current] = 0;
  bool finish = false;
  while (!finish) {
    int min = 100;
    int min_ind = -1;
    for (int i = 0; i < n; i++) {
      if (i == current) continue;
      if (weights[current][i] == 0) continue;
      int d = weights[current][i] + dist[current];
      if (min_ind == -1 && !visited[i]) {
        min_ind = i;
        min = d;
      }
      if (d < dist[i]) {
        dist[i] = d;
        parent[i] = current;
        if (d < min && !visited[i]) {
          min = d;
          min_ind = i;
        }
      }
    }
    visited[current] = 1;
    current = min_ind;
    finish = true;
    for (int i = 0; i < n; i++) {
      if (visited[i] == 0) {
        if (current == -1) current = i;
        finish = false;
      }
    }
    //if (current == -1) finish = true;
  }
  //printf("%d:\n", v);
  //printf("dist:\n");
  for (int i = 0; i < n; i++) {
    //printf("%3d ", dist[i]);
  }
  //printf("\n");
  //printf("parent:\n");
  for (int i = 0; i < n; i++) {
    //printf("%3d ", parent[i]);
  }
  //printf("\n");
  if (isDistNull) free(dist);
  if (isParentNull) free(parent);
  free(visited);
  //free(dist);
}

int max_dist_verticies(struct Graph *graph, int *v1, int *v2) {
  int n = graph->n;
  int *dist = malloc(sizeof(int) * n);
  int max = 0;
  for (int i = 0; i < n; i++) {
    dijkstra(graph, i, dist, NULL);
    for (int j = i + 1; j < n; j++) {
      if (dist[j] > max) {
        max = dist[j];
        *v1 = i;
        *v2 = j;
      }
    }
  }
  free(dist);
  return max;
}

void fill_matrix(struct Graph *graph, int edges, int *array) {
  int *allowed = malloc(sizeof(int) * 8);
  bool success = false;
  while (!success) {
    success = true;
    for (int i = 0; i < graph->n - 1; i++) {
      int allowed_size = get_allowed_positions(graph, i, i + 1, allowed);
      if (allowed_size == 0) {
        printf("bad\n");
        reset_matrix(graph);
        success = false;
        break;
      }
      int num = allowed[rand() % allowed_size];
      int weight = (rand() % 3) + 1;
      graph->doors[i][i + 1] = num;
      graph->weights[i][i + 1] = weight;
      graph->weights[i + 1][i] = weight;
      if (num > 3) graph->doors[i + 1][i] = num - 4;
      else graph->doors[i + 1][i] = num + 4;
    }
    if (!success) {
      continue;
    }
    for (int k = 0; k < edges; k++) {
      int i, j;
      if (array[k] != -1) {
        f1to2(graph->n, 2, k, &i, &j);
        int allowed_size = get_allowed_positions(graph, i, j, allowed);
        if (allowed_size == 0) {
          printf("bad\n");
          reset_matrix(graph);
          success = false;
          break;
        }
        int num = allowed[rand() % allowed_size];
        int weight = (rand() % 3) + 1;
        graph->weights[i][j] = weight;
        graph->weights[j][i] = weight;
        graph->doors[i][j] = num;
        if (num > 3) graph->doors[j][i] = num - 4;
        else graph->doors[j][i] = num + 4;
      }
    }
    if (!success) continue;
  }
  free(allowed);
}

void reset_matrix(struct Graph *graph) {
  int n = graph->n;
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      graph->doors[i][j] = 0;
      graph->weights[i][j] = 0;
    }
  }
}

int sum_of_n(int n) {
  return n * (n + 1) / 2;
}

int edges_to_place(int n) {
  return edges_count(n) - n + 1;
}

int edges_count(int n) {
  //return (int) (2 * n);
  //return (int) (2.5 * n);
  return (int) (1.5 * n);
}

void place_elements(int *array, int n, int k) {
  for (int i = 0; i < n; i++) array[i] = -1;
  // select positions for k = totalEdges elements from n = 8 (k < n).
  for (int _k = 0; _k < k; _k++) {
    int rnd = 1 + (rand() % n);
    int ind = 0;
    for (int r = 0; r < rnd; r++) {
      ind++;
      if (ind == n) {
        ind = 0;
      }
      while (array[ind] != -1) {
        ind++;
        if (ind == n) {
          ind = 0;
        }
      }
    }
    array[ind] = _k;
  }
}


