#ifndef EXAMPLE_GRAPH_H
#define EXAMPLE_GRAPH_H

#include "graph.h"

/* Maior lado cujo quadrado (número de vértices) ainda cabe em um int. */
#define EXAMPLE_GRID_MAX_SIDE 46340

/*
 * Monta uma grade side x side (side² vértices): cada vértice liga no
 * vizinho da direita e no de baixo. O vértice da linha r e coluna c é o
 * r * side + c. side deve estar entre 1 e EXAMPLE_GRID_MAX_SIDE.
 * Quem chama é responsável por liberar o grafo com graph_destroy.
 * Retorna NULL em caso de erro.
 */
Graph *example_graph_build_grid(int side);

#endif
