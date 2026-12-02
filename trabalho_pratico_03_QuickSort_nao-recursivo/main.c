
#include <stdio.h>
#include <stdlib.h>
#include "pilha.h"

#define PILHA_MAX 64   

void troca(int * a, int * b){
    int temp = *a;
    *a = *b;
    *b = temp;
}

int particiona(int * vetor, int inicio, int fim){
    int pivo = vetor[fim];
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++){
        if (vetor[j] <= pivo){
            i++;
            troca(&vetor[i], &vetor[j]);
        }
    }
    troca(&vetor[i + 1], &vetor[fim]);
    return i + 1;
}

void empilha_particao(t_stack * stack, int inicio, int fim){
    if (inicio >= fim) return;
    push(stack, inicio);
    push(stack, fim);
}

void quicksort_iterativo(int * vetor, int n){
    t_stack * stack = create_stack(PILHA_MAX);
    if (stack == NULL) return;

    int inicio, fim, pivo;
    empilha_particao(stack, 0, n - 1);

    while (!is_empty(stack)){
        pop(stack, &fim);
        pop(stack, &inicio);
        pivo = particiona(vetor, inicio, fim);

        if (pivo - inicio > fim - pivo){
            empilha_particao(stack, inicio, pivo - 1);
            empilha_particao(stack, pivo + 1, fim);
        } else {
            empilha_particao(stack, pivo + 1, fim);
            empilha_particao(stack, inicio, pivo - 1);
        }
    }
    destroy_stack(stack);
}

int main(){
    int n;
    scanf("%d", &n);

    int * vetor = malloc(sizeof(int) * n);
    if (vetor == NULL) return 1;

    for (int i = 0; i < n; i++){
        scanf("%d", &vetor[i]);
    }

    quicksort_iterativo(vetor, n);

    for (int i = 0; i < n; i++){
        if (i > 0) printf(" ");
        printf("%d", vetor[i]);
    }
    printf("\n");

    free(vetor);
    return 0;
}
