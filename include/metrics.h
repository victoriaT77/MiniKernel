#ifndef METRICS_H
#define METRICS_H

#include "pcb.h"

// Bandera global para controlar el ciclo de vida del hilo de metricas
extern int simulacion_activa;

void iniciar_metricas();
void registrar_finalizacion(pcb_t *pcb);
void mostrar_reporte_final();

// Funcion que ejecutara el hilo independiente de metricas
void* metrics_thread_func(void *args);

#endif
