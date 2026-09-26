#ifndef QUEUE_H
#define QUEUE_H

#include <stdbool.h>

/* Fila circular de inteiros com capacidade fixa. */
typedef struct Queue Queue;

Queue *queue_create(int capacity);
void queue_destroy(Queue *queue);

bool queue_is_empty(const Queue *queue);
bool queue_is_full(const Queue *queue);

/* Retornam false se a operação não for possível (fila cheia / vazia). */
bool queue_enqueue(Queue *queue, int value);
bool queue_dequeue(Queue *queue, int *value);

#endif
