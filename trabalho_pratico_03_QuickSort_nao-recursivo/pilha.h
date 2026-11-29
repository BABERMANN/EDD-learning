#ifndef PILHA_H
#define PILHA_H

#include <stdbool.h>

typedef struct t_stack t_stack;

t_stack *stack_create(int capacity);
void stack_destroy(t_stack *stack);

bool stack_push(t_stack *stack, int value);
bool stack_pop(t_stack *stack, int *value);

bool stack_is_empty(const t_stack *stack);
bool stack_is_full(const t_stack *stack);

#endif