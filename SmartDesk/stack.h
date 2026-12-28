#ifndef STACK_H
#define STACK_H

#include "utils.h"

// Stack structure for undo/redo
typedef struct Stack Stack;

// Create empty stack
Stack *stack_create(void);

// Check if stack is empty
int stack_is_empty(Stack *s);

// Push an undo record onto the stack
void stack_push(Stack *s, int operation_type, int ticket_id, const char *old_value, const char *new_value);

// Pop an undo record from the stack
// Returns 0 if stack was empty, 1 otherwise
int stack_pop(Stack *s, int *operation_type, int *ticket_id, char *old_value, char *new_value);

// Get stack size
int stack_size(Stack *s);

// Destroy stack and free all memory
void stack_destroy(Stack *s);

// Print stack contents (for debugging)
void stack_print(Stack *s);

#endif // STACK_H