#ifndef PILHA_H
#define PILHA_H

typedef struct{
    int max;
    int * pilha;
    int top_index;
}t_stack;

t_stack * create_stack(int maximo);
void destroy_stack(t_stack * stack);
int is_full(t_stack * stack);
int is_empty(t_stack * stack);
int push(t_stack * stack, int element);
int pop(t_stack * stack, int * removed_element);
int peek(t_stack * stack, int * topo);

#endif
