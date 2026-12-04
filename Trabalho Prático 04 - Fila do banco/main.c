#include <stdio.h>
#include "fila.h"

#define CLIENTES_MAX 100
#define PRIORIDADES_SEGUIDAS_MAX 3

void add_client(t_queue * geral, t_queue * prioridade, char tipo, char * nome){
    if (tipo == 'p') enqueue(prioridade, nome);
    else enqueue(geral, nome);
}

int should_call_priority(t_queue * geral, t_queue * prioridade, int seguidas){
    if (is_empty(prioridade)) return 0;
    if (is_empty(geral)) return 1;
    return seguidas < PRIORIDADES_SEGUIDAS_MAX;
}

void call_next(t_queue * geral, t_queue * prioridade, t_queue * atendidos, int * seguidas){
    char nome[NAME_SIZE];

    if (is_empty(geral) && is_empty(prioridade)) return;

    if (should_call_priority(geral, prioridade, *seguidas)){
        dequeue(prioridade, nome);
        (*seguidas)++;
    } else {
        dequeue(geral, nome);
        *seguidas = 0;
    }
    enqueue(atendidos, nome);
}

void print_served(t_queue * atendidos){
    char nome[NAME_SIZE];

    while (dequeue(atendidos, nome)){
        printf("%s\n", nome);
    }
}

void run_bank(t_queue * geral, t_queue * prioridade, t_queue * atendidos){
    char comando;
    char nome[NAME_SIZE];
    int seguidas = 0;

    while (scanf(" %c", &comando) == 1){
        if (comando == 'p' || comando == 'g'){
            scanf("%49s", nome);
            add_client(geral, prioridade, comando, nome);
        } else if (comando == 's'){
            call_next(geral, prioridade, atendidos, &seguidas);
        } else if (comando == 'f'){
            print_served(atendidos);
            return;
        }
    }
}

int main(){
    t_queue * geral = create_queue(CLIENTES_MAX);
    t_queue * prioridade = create_queue(CLIENTES_MAX);
    t_queue * atendidos = create_queue(CLIENTES_MAX);

    if (geral == NULL || prioridade == NULL || atendidos == NULL) return 1;

    run_bank(geral, prioridade, atendidos);

    destroy_queue(geral);
    destroy_queue(prioridade);
    destroy_queue(atendidos);
    return 0;
}
