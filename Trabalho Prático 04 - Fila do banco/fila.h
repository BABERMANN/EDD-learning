#ifndef FILA_H
#define FILA_H

#define NAME_SIZE 50

typedef struct{
    char name[NAME_SIZe];
}t_client;

typedef struct{
    int max;
    int size;
    int first_index;
    t_client * clients;
}t_queue;

t_queue * create_queue(int maximo);
void destroy_queue(t_queue * queue);
int is_full(t_queue * queue);
int is_empty(t_queue * queue);
int enqueue(t_queue * queue, char * name);
int dequeue(t_queue * queue, char * name);

#endif
