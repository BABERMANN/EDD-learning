#include <stdlib.h>
#include "pilha.h"

t_stack * create_stack(int maximo){
    if (maximo <= 0) return NULL;
    t_stack * stack = malloc(sizeof(t_stack));
    if (stack == NULL) return NULL;
    stack->max = maximo;
    stack->pilha = malloc(sizeof(int) * stack->max);
    if (stack->pilha == NULL){
        free(stack);
        return NULL;
    }
    stack->top_index = -1;
    return stack;
}

void destroy_stack(t_stack * stack){
    if (stack == NULL) return;
    free(stack->pilha);
    free(stack);
}

int is_full(t_stack * stack){
    return stack->max == stack->top_index + 1;
}

int is_empty(t_stack * stack){
    return stack->top_index == -1;
}

int push(t_stack * stack, int element){
    if (is_full(stack)) return 0;
    stack->top_index++;
    stack->pilha[stack->top_index] = element;
    return 1;
}

int pop(t_stack * stack, int * removed_element){
    if (is_empty(stack)) return 0;
    *removed_element = stack->pilha[stack->top_index];
    stack->top_index--;
    return 1;
}

int peek(t_stack * stack, int * topo){
    if (is_empty(stack)) return 0;
    *topo = stack->pilha[stack->top_index];
    return 1;
}
