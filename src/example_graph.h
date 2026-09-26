#ifndef EXAMPLE_GRAPH_H
#define EXAMPLE_GRAPH_H

#include "graph.h"

/*
 * Monta o grafo de exemplo usado pelo programa.
 * Quem chama é responsável por liberá-lo com graph_destroy.
 * Retorna NULL em caso de erro.
 */
Graph *example_graph_build(void);

#endif
