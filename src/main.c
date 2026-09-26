#include <stdio.h>
#include <stdlib.h>

#include "bfs.h"
#include "example_graph.h"
#include "graph.h"

#define SOURCE 0

int main(void) {
    Graph *graph = example_graph_build();
    if (graph == NULL) {
        fprintf(stderr, "Erro: nao foi possivel montar o grafo\n");
        return EXIT_FAILURE;
    }

    int *order = malloc((size_t)graph_num_vertices(graph) * sizeof *order);
    if (order == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente\n");
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    int count = bfs(graph, SOURCE, order);
    if (count < 0) {
        fprintf(stderr, "Erro: falha ao executar a BFS\n");
        free(order);
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    printf("\nBFS a partir do vertice %d:", SOURCE);
    for (int i = 0; i < count; i++) {
        printf(" %d", order[i]);
    }
    printf("\n\n");

    free(order);
    graph_destroy(graph);
    return EXIT_SUCCESS;
}
