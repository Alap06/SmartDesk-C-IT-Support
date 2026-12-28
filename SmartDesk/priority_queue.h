#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "utils.h"

// Priority Queue structure
typedef struct PriorityQueue PriorityQueue;

// Create empty priority queue
PriorityQueue *pq_create(void);

// Check if priority queue is empty
int pq_is_empty(PriorityQueue *pq);

// Insert ticket with priority (maintains order: Critical > High > Medium > Low, oldest first within same priority)
void pq_insert(PriorityQueue *pq, int ticket_id, int priority);

// Remove and return highest priority ticket ID
int pq_remove(PriorityQueue *pq);

// Get highest priority without removing
int pq_peek(PriorityQueue *pq);

// Get priority queue count
int pq_count(PriorityQueue *pq);

// Destroy priority queue and free memory
void pq_destroy(PriorityQueue *pq);

// Print priority queue order
void pq_print(PriorityQueue *pq);

#endif // PRIORITY_QUEUE_H