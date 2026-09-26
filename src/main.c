#include <stdio.h>
#include <stdlib.h>

#include "bfs.h"
#include "graph.h"

#define NUM_VERTICES 6
#define SOURCE 0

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

static Graph *build_example_graph(void) {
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

int main(void) {
    Graph *graph = build_example_graph();
    if (graph == NULL) {
        fprintf(stderr, "Erro: nao foi possivel montar o grafo\n");
        return EXIT_FAILURE;
    }

    int order[NUM_VERTICES];
    int count = bfs(graph, SOURCE, order);
    if (count < 0) {
        fprintf(stderr, "Erro: falha ao executar a BFS\n");
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    printf("\nBFS a partir do vertice %d:", SOURCE);
    for (int i = 0; i < count; i++) {
        printf(" %d", order[i]);
    }
    printf("\n\n");

    graph_destroy(graph);
    return EXIT_SUCCESS;
}
