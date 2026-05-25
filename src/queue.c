#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
#include "sync.h"

// Inicializar el mutex y la variable de condicion globales
pthread_mutex_t queue_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t queue_cond = PTHREAD_COND_INITIALIZER;

// Crea una cola vacia
queue_t* create_queue() {
    queue_t *q = (queue_t*)malloc(sizeof(queue_t));
    q->front = NULL;
    q->rear = NULL;
    return q;
}

// Verifica si la cola esta vacia (Debe llamarse con el mutex bloqueado)
int is_empty(queue_t *q) {
    return q->front == NULL;
}

// Insertar un proceso al final de la cola (Seguro para hilos)
void queue_push(queue_t *q, pcb_t *pcb) {
    node_t *temp = (node_t*)malloc(sizeof(node_t));
    temp->pcb = pcb;
    temp->next = NULL;

    // --- ENTRADA A LA ZONA CRITICA ---
    pthread_mutex_lock(&queue_mutex);

    if (q->rear == NULL) {
        q->front = temp;
        q->rear = temp;
    } else {
        q->rear->next = temp;
        q->rear = temp;
    }

    // Avisamos a las CPUs que se durmieron porque la cola estaba vacia
    pthread_cond_signal(&queue_cond);

    pthread_mutex_unlock(&queue_mutex);
    // --- SALIDA DE LA ZONA CRITICA ---
}

// Extraer el primer proceso de la cola (Seguro para hilos)
pcb_t* queue_pop(queue_t *q) {
    // --- ENTRADA A LA ZONA CRITICA ---
    pthread_mutex_lock(&queue_mutex);

    // Si la cola esta vacia, la CPU se duerme de forma segura hasta que el generador meta un proceso
    while (is_empty(q)) {
        pthread_cond_wait(&queue_cond, &queue_mutex);
    }

    node_t *temp = q->front;
    pcb_t *pcb = temp->pcb;

    q->front = q->front->next;

    if (q->front == NULL) {
        q->rear = NULL;
    }

    free(temp); // Liberamos el nodo que la lista ya no necesita

    pthread_mutex_unlock(&queue_mutex);
    // --- SALIDA DE LA ZONA CRITICA ---

    return pcb;
}