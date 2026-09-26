#include "queue.h"

#include <stdlib.h>

struct Queue {
    int *items;
    int capacity;
    int head;   /* índice do próximo elemento a sair */
    int size;   /* quantidade de elementos na fila */
};

Queue *queue_create(int capacity) {
    if (capacity <= 0) {
        return NULL;
    }

    Queue *queue = malloc(sizeof *queue);
    if (queue == NULL) {
        return NULL;
    }

    queue->items = malloc((size_t)capacity * sizeof *queue->items);
    if (queue->items == NULL) {
        free(queue);
        return NULL;
    }

    queue->capacity = capacity;
    queue->head = 0;
    queue->size = 0;
    return queue;
}

void queue_destroy(Queue *queue) {
    if (queue == NULL) {
        return;
    }
    free(queue->items);
    free(queue);
}

bool queue_is_empty(const Queue *queue) {
    return queue->size == 0;
}

bool queue_is_full(const Queue *queue) {
    return queue->size == queue->capacity;
}

bool queue_enqueue(Queue *queue, int value) {
    if (queue_is_full(queue)) {
        return false;
    }
    /* O módulo faz o índice "dar a volta" ao chegar no fim do vetor. */
    int tail = (queue->head + queue->size) % queue->capacity;
    queue->items[tail] = value;
    queue->size++;
    return true;
}

bool queue_dequeue(Queue *queue, int *value) {
    if (queue_is_empty(queue)) {
        return false;
    }
    *value = queue->items[queue->head];
    queue->head = (queue->head + 1) % queue->capacity;
    queue->size--;
    return true;
}
