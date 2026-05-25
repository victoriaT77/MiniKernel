#ifndef CPU_H
#define CPU_H

#include "queue.h"

// Estructura para pasarle datos útiles a cada hilo de la CPU
typedef struct {
    int cpu_id;
    queue_t *ready_queue;
    int quantum;
} cpu_args_t;

// Función que ejecutará cada hilo de CPU
void* cpu_cycle(void *args);

#endif