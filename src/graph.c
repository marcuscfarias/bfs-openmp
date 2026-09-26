#include "graph.h"

#include <stdlib.h>

#define INITIAL_CAPACITY 4

/* Vetor dinâmico com os vizinhos de um vértice. */
typedef struct {
    int *neighbors;
    int degree;
    int capacity;
} AdjList;

struct Graph {
    int num_vertices;
    AdjList *adj;
};

Graph *graph_create(int num_vertices) {
    if (num_vertices <= 0) {
        return NULL;
    }

    Graph *graph = malloc(sizeof *graph);
    if (graph == NULL) {
        return NULL;
    }

    /* calloc zera tudo: cada lista começa vazia (NULL, grau 0). */
    graph->adj = calloc((size_t)num_vertices, sizeof *graph->adj);
    if (graph->adj == NULL) {
        free(graph);
        return NULL;
    }

    graph->num_vertices = num_vertices;
    return graph;
}

void graph_destroy(Graph *graph) {
    if (graph == NULL) {
        return;
    }
    for (int v = 0; v < graph->num_vertices; v++) {
        free(graph->adj[v].neighbors);
    }
    free(graph->adj);
    free(graph);
}

static bool is_valid_vertex(const Graph *graph, int v) {
    return v >= 0 && v < graph->num_vertices;
}

static bool adj_list_contains(const AdjList *list, int v) {
    for (int i = 0; i < list->degree; i++) {
        if (list->neighbors[i] == v) {
            return true;
        }
    }
    return false;
}

static bool adj_list_append(AdjList *list, int v) {
    if (list->degree == list->capacity) {
        /* Dobrar a capacidade mantém o custo médio de inserção constante. */
        int new_capacity = list->capacity == 0 ? INITIAL_CAPACITY
                                               : list->capacity * 2;
        int *resized = realloc(list->neighbors,
                               (size_t)new_capacity * sizeof *resized);
        if (resized == NULL) {
            return false;
        }
        list->neighbors = resized;
        list->capacity = new_capacity;
    }
    list->neighbors[list->degree++] = v;
    return true;
}

bool graph_add_edge(Graph *graph, int u, int v) {
    if (!is_valid_vertex(graph, u) || !is_valid_vertex(graph, v) || u == v) {
        return false;
    }
    if (adj_list_contains(&graph->adj[u], v)) {
        return false;
    }

    if (!adj_list_append(&graph->adj[u], v)) {
        return false;
    }
    if (!adj_list_append(&graph->adj[v], u)) {
        /* Desfaz a primeira metade para não deixar a aresta "só de ida". */
        graph->adj[u].degree--;
        return false;
    }
    return true;
}

int graph_num_vertices(const Graph *graph) {
    return graph->num_vertices;
}

int graph_degree(const Graph *graph, int v) {
    return graph->adj[v].degree;
}

const int *graph_neighbors(const Graph *graph, int v) {
    return graph->adj[v].neighbors;
}
