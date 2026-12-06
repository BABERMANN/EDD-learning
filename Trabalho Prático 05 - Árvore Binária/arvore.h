#ifndef ARVORE_H
#define ARVORE_H

typedef struct _node{
    char letra;
    struct _node * dir;
    struct _node * esq;
}t_node;

typedef struct{
    t_node * root;
}t_binary_tree;

t_binary_tree * create_tree();
void destroy_tree(t_binary_tree * tree);
int build_tree(t_binary_tree * tree, char * expressao);
void print_pre_order(t_binary_tree * tree);
void print_in_order(t_binary_tree * tree);
void print_post_order(t_binary_tree * tree);
int get_height(t_binary_tree * tree, char letra, int * altura);
void print_tree(t_binary_tree * tree);

#endif
