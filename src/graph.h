#ifndef GRAPH_H
#define GRAPH_H

#include <stdbool.h>

/*
 * Grafo não direcionado, simples e não ponderado, representado por
 * lista de adjacência. Os vértices são numerados de 0 a num_vertices - 1.
 */
typedef struct Graph Graph;

Graph *graph_create(int num_vertices);
void graph_destroy(Graph *graph);

/*
 * Liga os vértices u e v nos dois sentidos.
 * Retorna false se algum vértice for inválido, se u == v (laço)
 * ou se a aresta já existir, pois o grafo é simples.
 */
bool graph_add_edge(Graph *graph, int u, int v);

int graph_num_vertices(const Graph *graph);
int graph_degree(const Graph *graph, int v);

/* Vetor com os vizinhos de v; seu tamanho é graph_degree(graph, v). */
const int *graph_neighbors(const Graph *graph, int v);

#endif
