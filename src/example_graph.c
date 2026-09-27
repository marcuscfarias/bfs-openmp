#include "example_graph.h"

#include <stdio.h>

Graph *example_graph_build_grid(int side) {
    if (side < 1 || side > EXAMPLE_GRID_MAX_SIDE) {
        return NULL;
    }

    Graph *graph = graph_create(side * side);
    if (graph == NULL) {
        return NULL;
    }

    for (int r = 0; r < side; r++) {
        for (int c = 0; c < side; c++) {
            int v = r * side + c;
            /* A última coluna não tem vizinho à direita, e a última linha não tem vizinho abaixo. */
            bool ok = true;
            if (c + 1 < side) {
                ok = ok && graph_add_edge(graph, v, v + 1);
            }
            if (r + 1 < side) {
                ok = ok && graph_add_edge(graph, v, v + side);
            }
            if (!ok) {
                fprintf(stderr, "Erro: falha ao ligar o vertice %d na grade\n", v);
                graph_destroy(graph);
                return NULL;
            }
        }
    }
    return graph;
}
