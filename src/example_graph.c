#include "example_graph.h"

#include <stdio.h>

#define NUM_VERTICES 6

/*
 * Grafo de exemplo (não direcionado, simples, não ponderado e conexo):
 *
 *     0 ─── 1
 *     │     │ \
 *     2 ─── 3 ─── 4
 *           │
 *           5
 */
static const int EDGES[][2] = {
    {0, 1}, {0, 2},
    {1, 3}, {1, 4},
    {2, 3},
    {3, 4}, {3, 5},
};

Graph *example_graph_build(void) {
    Graph *graph = graph_create(NUM_VERTICES);
    if (graph == NULL) {
        return NULL;
    }

    size_t num_edges = sizeof EDGES / sizeof EDGES[0];
    for (size_t i = 0; i < num_edges; i++) {
        if (!graph_add_edge(graph, EDGES[i][0], EDGES[i][1])) {
            fprintf(stderr, "Erro: aresta invalida (%d, %d)\n",
                    EDGES[i][0], EDGES[i][1]);
            graph_destroy(graph);
            return NULL;
        }
    }
    return graph;
}
