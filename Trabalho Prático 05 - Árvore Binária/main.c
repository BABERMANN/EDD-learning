#include <stdio.h>
#include <string.h>
#include "arvore.h"

#define COMANDO_SIZE 16
#define EXPRESSAO_MAX 4096

void run_create(t_binary_tree * tree){
    char expressao[EXPRESSAO_MAX];

    if (fgets(expressao, EXPRESSAO_MAX, stdin) == NULL || !build_tree(tree, expressao)){
        printf("invalid\n");
    }
}

void run_height(t_binary_tree * tree){
    char letra;
    int altura;

    if (scanf(" %c", &letra) != 1) return;

    if (get_height(tree, letra, &altura)) printf("%d\n", altura);
    else printf("node not found\n");
}

int run_command(t_binary_tree * tree, char * comando){
    if (strcmp(comando, "create") == 0) run_create(tree);
    else if (strcmp(comando, "pre") == 0) print_pre_order(tree);
    else if (strcmp(comando, "in") == 0) print_in_order(tree);
    else if (strcmp(comando, "post") == 0) print_post_order(tree);
    else if (strcmp(comando, "height") == 0) run_height(tree);
    else if (strcmp(comando, "print") == 0) print_tree(tree);
    else if (strcmp(comando, "exit") == 0) return 0;
    return 1;
}

int main(){
    char comando[COMANDO_SIZE];
    t_binary_tree * tree = create_tree();

    if (tree == NULL) return 1;

    while (scanf("%15s", comando) == 1){
        if (!run_command(tree, comando)) break;
    }

    destroy_tree(tree);
    return 0;
}
