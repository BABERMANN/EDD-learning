#include <stdlib.h>
#include "pilha.h"

struct t_stack {
    int *data;
    int top;
    int capacity;
};

t_stack *stack_create(int capacity)
{
    if (capacity <= 0)
        return NULL;

    t_stack *stack = malloc(sizeof(t_stack));
    if (stack == NULL)
        return NULL;

    stack->data = malloc(capacity * sizeof(int));
    if (stack->data == NULL) {
        free(stack);
        return NULL;
    }

    stack->top = 0;
    stack->capacity = capacity;
    return stack;
}

void stack_destroy(t_stack *stack)
{
    if (stack == NULL)
        return;

    free(stack->data);
    free(stack);
}

bool stack_is_empty(const t_stack *stack)
{
    return stack->top == 0;
}

bool stack_is_full(const t_stack *stack)
{
    return stack->top == stack->capacity;
}

bool stack_push(t_stack *stack, int value)
{
    if (stack_is_full(stack))
        return false;

    stack->data[stack->top] = value;
    stack->top++;
    return true;
}

bool stack_pop(t_stack *stack, int *value)
{
    if (stack_is_empty(stack))
        return false;

    stack->top--;
    *value = stack->data[stack->top];
    return true;
}