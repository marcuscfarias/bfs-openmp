#include "bfs.h"

#include <stdbool.h>
#include <stdlib.h>

#include "queue.h"

int bfs(const Graph *graph, int source, int *order) {
    
    int n = graph_num_vertices(graph);
    if (source < 0 || source >= n) {
        return -1;
    }

    bool *visited = calloc((size_t)n, sizeof *visited);
    
    /* Cada vértice entra na fila no máximo uma vez, então n basta. */
    Queue *queue = queue_create(n);
    if (visited == NULL || queue == NULL) {
        free(visited);
        queue_destroy(queue);
        return -1;
    }

    int count = 0;

    /* Marcar ao enfileirar (e não ao desenfileirar) evita duplicatas na fila. */
    visited[source] = true;
    queue_enqueue(queue, source);

    int current;
    while (queue_dequeue(queue, &current)) {
        order[count++] = current;

        const int *neighbors = graph_neighbors(graph, current);
        int degree = graph_degree(graph, current);
        for (int i = 0; i < degree; i++) {
            int next = neighbors[i];
            if (!visited[next]) {
                visited[next] = true;
                queue_enqueue(queue, next);
            }
        }
    }

    free(visited);
    queue_destroy(queue);
    return count;
}
