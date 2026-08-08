#ifndef GRAPH_H
#define GRAPH_H

//#include <world.h>

struct Graph {
  int n;
  int **doors;
  int **weights;
  int *edges_array;
};

struct Graph init_graph(int _n);

void reset_matrix(struct Graph *graph);

int edges_count(int n);

int edges_to_place(int n);

void place_elements(int *array, int n, int k);

void dijkstra(struct Graph *graph, int v, int *dist, int *parent);

int max_dist_verticies(struct Graph *graph, int *v1, int *v2);

int sum_of_n(int n);

void f2to1(int n, int offset, int i, int j, int *result);

void f1to2(int n, int offset, int a, int *i, int *j);

void print_graph(struct Graph *graph);

void print_graph_doors(struct Graph *graph);

int get_allowed_positions(struct Graph *graph, int _i, int _j, int *allowed);

void fill_matrix(struct Graph *graph, int edges, int *array);

#endif //GRAPH_H
