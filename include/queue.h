#ifndef QUEUE_H
#define QUEUE_H

#include "pcb.h"

// Nodo de la cola (Lista enlazada)
typedef struct node {
    pcb_t *pcb;
    struct node *next;
} node_t;

// Estructura de la cola
typedef struct {
    node_t *front;
    node_t *rear;
} queue_t;

// Funciones principales de la cola
queue_t* create_queue();
void queue_push(queue_t *q, pcb_t *pcb);
pcb_t* queue_pop(queue_t *q);
int is_empty(queue_t *q);

#endif