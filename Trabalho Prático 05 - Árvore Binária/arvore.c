#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include "arvore.h"

#define ESPACOS_POR_NIVEL 4

t_binary_tree * create_tree(){
    t_binary_tree * tree = malloc(sizeof(t_binary_tree));
    if (tree == NULL) return NULL;
    tree->root = NULL;
    return tree;
}

t_node * create_node(char letra){
    t_node * node = malloc(sizeof(t_node));
    if (node == NULL) return NULL;
    node->letra = letra;
    node->dir = NULL;
    node->esq = NULL;
    return node;
}


void destroy_branch(t_node * node){
    if (node == NULL) return;
    destroy_branch(node->esq);
    destroy_branch(node->dir);
    free(node);
}

void destroy_tree(t_binary_tree * tree){
    if (tree == NULL) return;
    destroy_branch(tree->root);
    free(tree);
}


void skip_spaces(char * expressao, int * pos){
    while (isspace((unsigned char) expressao[*pos])) (*pos)++;
}

int consume(char * expressao, int * pos, char esperado){
    skip_spaces(expressao, pos);
    if (expressao[*pos] != esperado) return 0;
    (*pos)++;
    return 1;
}

int is_letra_valida(char letra){
    return letra != '\0' && letra != '(' && letra != ')' && letra != ',' && !isspace((unsigned char) letra);
}

t_node * read_node(char * expressao, int * pos, int * valido);

t_node * read_child(char * expressao, int * pos, int * valido){
    if (!consume(expressao, pos, ',')){
        *valido = 0;
        return NULL;
    }
    return read_node(expressao, pos, valido);
}

t_node * read_node(char * expressao, int * pos, int * valido){
    if (!consume(expressao, pos, '(')){
        *valido = 0;
        return NULL;
    }
    if (consume(expressao, pos, ')')) return NULL;

    char letra = expressao[*pos];
    if (!is_letra_valida(letra)){
        *valido = 0;
        return NULL;
    }
    (*pos)++;

    t_node * node = create_node(letra);
    if (node == NULL){
        *valido = 0;
        return NULL;
    }

    node->esq = read_child(expressao, pos, valido);
    if (*valido) node->dir = read_child(expressao, pos, valido);
    if (*valido && !consume(expressao, pos, ')')) *valido = 0;

    if (!*valido){
        destroy_branch(node);
        return NULL;
    }
    return node;
}

int build_tree(t_binary_tree * tree, char * expressao){
    int pos = 0;
    int valido = 1;
    t_node * root = read_node(expressao, &pos, &valido);

    skip_spaces(expressao, &pos);
    if (valido && expressao[pos] != '\0') valido = 0;

    if (!valido){
        destroy_branch(root);
        return 0;
    }
    destroy_branch(tree->root);
    tree->root = root;
    return 1;
}



void visit(t_node * node, int * primeiro){
    if (!*primeiro) printf(" ");
    printf("%c", node->letra);
    *primeiro = 0;
}

void pre_order(t_node * node, int * primeiro){
    if (node == NULL) return;
    visit(node, primeiro);
    pre_order(node->esq, primeiro);
    pre_order(node->dir, primeiro);
}

void in_order(t_node * node, int * primeiro){
    if (node == NULL) return;
    in_order(node->esq, primeiro);
    visit(node, primeiro);
    in_order(node->dir, primeiro);
}

void post_order(t_node * node, int * primeiro){
    if (node == NULL) return;
    post_order(node->esq, primeiro);
    post_order(node->dir, primeiro);
    visit(node, primeiro);
}

void print_pre_order(t_binary_tree * tree){
    int primeiro = 1;
    pre_order(tree->root, &primeiro);
    printf("\n");
}

void print_in_order(t_binary_tree * tree){
    int primeiro = 1;
    in_order(tree->root, &primeiro);
    printf("\n");
}

void print_post_order(t_binary_tree * tree){
    int primeiro = 1;
    post_order(tree->root, &primeiro);
    printf("\n");
}



t_node * find_node(t_node * node, char letra){
    if (node == NULL) return NULL;
    if (node->letra == letra) return node;

    t_node * achado = find_node(node->esq, letra);
    if (achado != NULL) return achado;
    return find_node(node->dir, letra);
}

int node_height(t_node * node){
    if (node == NULL) return -1;

    int altura_esq = node_height(node->esq);
    int altura_dir = node_height(node->dir);

    if (altura_esq > altura_dir) return altura_esq + 1;
    return altura_dir + 1;
}

int get_height(t_binary_tree * tree, char letra, int * altura){
    t_node * node = find_node(tree->root, letra);
    if (node == NULL) return 0;
    *altura = node_height(node);
    return 1;
}



void print_branch(t_node * node, int nivel){
    if (node == NULL) return;
    print_branch(node->dir, nivel + 1);
    printf("%*s%c\n", nivel * ESPACOS_POR_NIVEL, "", node->letra);
    print_branch(node->esq, nivel + 1);
}

void print_tree(t_binary_tree * tree){
    print_branch(tree->root, 0);
}
