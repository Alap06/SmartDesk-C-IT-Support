#include "stack.h"

// Create empty stack
Stack *stack_create(void) {
    Stack *s = (Stack *)malloc(sizeof(Stack));
    if (!s) {
        fprintf(stderr, "Memory allocation failed for stack\n");
        exit(EXIT_FAILURE);
    }
    s->top = NULL;
    s->size = 0;
    return s;
}

// Check if stack is empty
int stack_is_empty(Stack *s) {
    return s->size == 0;
}

// Push an undo record onto the stack
void stack_push(Stack *s, int operation_type, int ticket_id, const char *old_value, const char *new_value) {
    StackNode *new_node = (StackNode *)malloc(sizeof(StackNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation failed for stack node\n");
        exit(EXIT_FAILURE);
    }
    new_node->operation_type = operation_type;
    new_node->ticket_id = ticket_id;
    safe_strcpy(new_node->old_value, old_value, MAX_DESC);
    safe_strcpy(new_node->new_value, new_value, MAX_DESC);
    new_node->next = s->top;
    s->top = new_node;
    s->size++;
}

// Pop an undo record from the stack
// Returns 0 if stack was empty, 1 otherwise
int stack_pop(Stack *s, int *operation_type, int *ticket_id, char *old_value, char *new_value) {
    if (stack_is_empty(s)) {
        return 0;
    }
    StackNode *temp = s->top;
    *operation_type = temp->operation_type;
    *ticket_id = temp->ticket_id;
    safe_strcpy(old_value, temp->old_value, MAX_DESC);
    safe_strcpy(new_value, temp->new_value, MAX_DESC);
    s->top = s->top->next;
    free(temp);
    s->size--;
    return 1;
}

// Get stack size
int stack_size(Stack *s) {
    return s->size;
}

// Destroy stack and free all memory
void stack_destroy(Stack *s) {
    while (!stack_is_empty(s)) {
        stack_pop(s, NULL, NULL, NULL, NULL);
    }
    free(s);
}

// Print stack contents (for debugging)
void stack_print(Stack *s) {
    if (stack_is_empty(s)) {
        printf("Undo stack is empty.\n");
        return;
    }
    StackNode *current = s->top;
    printf("Undo stack (top to bottom):\n");
    int i = 1;
    while (current) {
        printf("  %d. Op %d, Ticket %d: %s -> %s\n", i++, 
               current->operation_type, current->ticket_id,
               current->old_value, current->new_value);
        current = current->next;
    }
}