#ifndef SYNC_H
#define SYNC_H

#include <pthread.h>

// Mutex global para proteger el acceso a la cola de listos
extern pthread_mutex_t queue_mutex;

// Variable de condicion para avisar a las CPUs cuando hay procesos nuevos
extern pthread_cond_t queue_cond;

#endif