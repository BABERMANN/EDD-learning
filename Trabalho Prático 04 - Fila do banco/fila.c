#include <stdlib.h>
#include <string.h>
#include "fila.h"

t_queue * create_queue(int maximo){
    if (maximo <= 0) return NULL;
    t_queue * queue = malloc(sizeof(t_queue));
    if (queue == NULL) return NULL;
    queue->clients = malloc(sizeof(t_client) * maximo);
    if (queue->clients == NULL){
        free(queue);
        return NULL;
    }
    queue->max = maximo;
    queue->size = 0;
    queue->first_index = 0;
    return queue;
}

void destroy_queue(t_queue * queue){
    if (queue == NULL) return;
    free(queue->clients);
    free(queue);
}

int is_full(t_queue * queue){
    return queue->size == queue->max;
}

int is_empty(t_queue * queue){
    return queue->size == 0;
}

int enqueue(t_queue * queue, char * name){
    if (is_full(queue)) return 0;
    int last_index = (queue->first_index + queue->size) % queue->max;
    strncpy(queue->clients[last_index].name, name, NAME_SIZE - 1);
    queue->clients[last_index].name[NAME_SIZE - 1] = '\0';
    queue->size++;
    return 1;
}

int dequeue(t_queue * queue, char * name){
    if (is_empty(queue)) return 0;
    strcpy(name, queue->clients[queue->first_index].name);
    queue->first_index = (queue->first_index + 1) % queue->max;
    queue->size--;
    return 1;
}
