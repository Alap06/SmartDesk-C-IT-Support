#include "queue.h"
#include "validation.h"

// Queue node definition (internal to this file)
typedef struct QueueNode {
    int ticket_id;
    struct QueueNode *next;
} QueueNode;

// Queue structure
struct Queue {
    QueueNode *front;
    QueueNode *rear;
    int size;
};

// Create empty queue
Queue *queue_create(void) {
    Queue *q = (Queue *)malloc(sizeof(Queue));
    if (!q) {
        fprintf(stderr, "Memory allocation failed for queue\n");
        exit(EXIT_FAILURE);
    }
    q->front = NULL;
    q->rear = NULL;
    q->size = 0;
    return q;
}

// Check if queue is empty
int queue_is_empty(Queue *q) {
    return q->size == 0;
}

// Enqueue a ticket ID
void queue_enqueue(Queue *q, int ticket_id) {
    QueueNode *new_node = (QueueNode *)malloc(sizeof(QueueNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed for queue node\n");
        exit(EXIT_FAILURE);
    }
    new_node->ticket_id = ticket_id;
    new_node->next = NULL;
    
    if (queue_is_empty(q)) {
        q->front = new_node;
        q->rear = new_node;
    } else {
        q->rear->next = new_node;
        q->rear = new_node;
    }
    q->size++;
}

// Dequeue a ticket ID (returns 0 if empty)
int queue_dequeue(Queue *q) {
    if (queue_is_empty(q)) {
        return 0;
    }
    QueueNode *temp = q->front;
    int ticket_id = temp->ticket_id;
    q->front = q->front->next;
    if (q->front == NULL) {
        q->rear = NULL;
    }
    free(temp);
    q->size--;
    return ticket_id;
}

// Get queue size
int queue_size(Queue *q) {
    return q->size;
}

// Destroy queue and free all memory
void queue_destroy(Queue *q) {
    while (!queue_is_empty(q)) {
        queue_dequeue(q);
    }
    free(q);
}

// Print all tickets in queue (for debugging)
void queue_print(Queue *q, Ticket *tickets, int num_tickets) {
    if (queue_is_empty(q)) {
        printf("No tickets in queue.\n");
        return;
    }
    printf("Incoming requests (%d):\n", q->size);
    QueueNode *current = q->front;
    while (current) {
        int i;
        for (i = 0; i < num_tickets; i++) {
            if (tickets[i].id == current->ticket_id) {
                printf("  Ticket %d: %s (Priority: %s, Status: %s)\n",
                       tickets[i].id, tickets[i].title,
                       priority_to_string(tickets[i].priority),
                       status_to_string(tickets[i].status));
                break;
            }
        }
        if (i >= num_tickets) {
            printf("  Ticket %d (not found in tickets array)\n", current->ticket_id);
        }
        current = current->next;
    }
}