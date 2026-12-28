#include "priority_queue.h"

// Create empty priority queue
PriorityQueue *pq_create(void) {
    PriorityQueue *pq = (PriorityQueue *)malloc(sizeof(PriorityQueue));
    if (!pq) {
        fprintf(stderr, "Memory allocation failed for priority queue\n");
        exit(EXIT_FAILURE);
    }
    pq->head = NULL;
    pq->count = 0;
    return pq;
}

// Check if priority queue is empty
int pq_is_empty(PriorityQueue *pq) {
    return pq->count == 0;
}

// Insert ticket with priority - maintains order: Critical(4) > High(3) > Medium(2) > Low(1)
// Within same priority, older tickets (lower ID) come first
void pq_insert(PriorityQueue *pq, int ticket_id, int priority) {
    PQNode *new_node = (PQNode *)malloc(sizeof(PQNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed for PQ node\n");
        exit(EXIT_FAILURE);
    }
    new_node->ticket_id = ticket_id;
    new_node->priority = priority;
    new_node->next = NULL;
    
    if (pq_is_empty(pq)) {
        pq->head = new_node;
    } else {
        // Find insertion point: higher priority first, then older ticket (lower ID) within same priority
        PQNode *current = pq->head;
        PQNode *prev = NULL;
        
        while (current) {
            // If new node has higher priority, insert before current
            if (new_node->priority > current->priority) {
                break;
            }
            // If same priority, if new node has older ticket (lower ID), insert before current
            else if (new_node->priority == current->priority && new_node->ticket_id < current->ticket_id) {
                break;
            }
            prev = current;
            current = current->next;
        }
        
        if (current == pq->head) {
            // Insert at head
            new_node->next = pq->head;
            pq->head = new_node;
        } else if (current == NULL) {
            // Insert at tail
            if (prev) {
                prev->next = new_node;
            }
        } else {
            // Insert between prev and current
            prev->next = new_node;
            new_node->next = current;
        }
    }
    pq->count++;
}

// Remove and return highest priority ticket ID
int pq_remove(PriorityQueue *pq) {
    if (pq_is_empty(pq)) {
        return 0;
    }
    PQNode *temp = pq->head;
    int ticket_id = temp->ticket_id;
    pq->head = pq->head->next;
    free(temp);
    pq->count--;
    return ticket_id;
}

// Get highest priority without removing
int pq_peek(PriorityQueue *pq) {
    if (pq_is_empty(pq)) {
        return 0;
    }
    return pq->head->ticket_id;
}

// Get priority queue count
int pq_count(PriorityQueue *pq) {
    return pq->count;
}

// Destroy priority queue and free all memory
void pq_destroy(PriorityQueue *pq) {
    while (!pq_is_empty(pq)) {
        pq_remove(pq);
    }
    free(pq);
}

// Print priority queue order (for debugging)
void pq_print(PriorityQueue *pq) {
    if (pq_is_empty(pq)) {
        printf("Priority queue is empty.\n");
        return;
    }
    PQNode *current = pq->head;
    printf("Priority queue order (highest first):\n");
    int i = 1;
    while (current) {
        printf("  %d. Ticket %d (Priority: %d)\n", i++, current->ticket_id, current->priority);
        current = current->next;
    }
}