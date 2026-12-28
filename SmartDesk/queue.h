#ifndef QUEUE_H
#define QUEUE_H

#include "utils.h"

// Queue structure (opaque - node struct defined in queue.c)
typedef struct Queue Queue;

// Queue operations
Queue *queue_create(void);
int queue_is_empty(Queue *q);
void queue_enqueue(Queue *q, int ticket_id);
int queue_dequeue(Queue *q);
int queue_size(Queue *q);
void queue_destroy(Queue *q);
void queue_print(Queue *q, Ticket *tickets, int num_tickets);

#endif // QUEUE_H