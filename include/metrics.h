#ifndef METRICS_H
#define METRICS_H

#include "pcb.h"

// Funciones para gestionar el rendimiento del planificador
void iniciar_metricas();
void registrar_finalizacion(pcb_t *pcb);
void mostrar_reporte_final();

#endif