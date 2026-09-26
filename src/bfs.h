#ifndef BFS_H
#define BFS_H

#include "graph.h"

/*
 * Percorre o grafo em largura a partir de `source` e grava em `order`
 * os vértices na ordem em que foram visitados.
 * `order` precisa ter espaço para graph_num_vertices(graph) inteiros.
 * Retorna quantos vértices foram visitados, ou -1 em caso de erro.
 */
int bfs(const Graph *graph, int source, int *order);

#endif
