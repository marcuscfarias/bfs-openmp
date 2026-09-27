#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "args.h"
#include "bfs.h"
#include "example_graph.h"
#include "graph.h"

#define SOURCE 0
#define DEFAULT_GRID_SIDE 10

/*
 * Tempo de relógio (wall-clock) em segundos. clock() não serve aqui:
 * ele soma o tempo de CPU de todas as threads, o que distorceria a
 * medição da versão com OpenMP.
 */
// static double now_seconds(void) {
//     struct timespec ts;
//     timespec_get(&ts, TIME_UTC);
//     return (double)ts.tv_sec + (double)ts.tv_nsec / 1e9;
// }

int main(int argc, char *argv[]) {
    int side = DEFAULT_GRID_SIDE;
    if (argc > 2 || (argc == 2 && !args_parse_grid_side(argv[1], &side))) {
        fprintf(stderr, "Uso: %s [lado]\n", argv[0]);
        fprintf(stderr, "  lado: inteiro de 1 a %d; o grafo tera lado x lado vertices "
                        "(padrao: %d)\n", EXAMPLE_GRID_MAX_SIDE, DEFAULT_GRID_SIDE);
        return EXIT_FAILURE;
    }

    Graph *graph = example_graph_build_grid(side);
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

    // double start = now_seconds();
    int count = bfs(graph, SOURCE, order);
    
    if (count < 0) {
        fprintf(stderr, "Erro: falha ao executar a BFS\n");
        free(order);
        graph_destroy(graph);
        return EXIT_FAILURE;
    }

    // double elapsed = now_seconds() - start;

    // printf("\nBFS a partir do vertice %d:", SOURCE);
    // for (int i = 0; i < count; i++) {
    //     printf(" %d", order[i]);
    // }
    // printf("\n\n");
    // printf("\nTempo da BFS: %.6f s\n\n", elapsed);

    free(order);
    graph_destroy(graph);
    return EXIT_SUCCESS;
}
