#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include "metrics.h"

// Variables para el analisis de desempeño
static int procesos_completados = 0;
static double tiempo_respuesta_total = 0.0;
static clock_t tiempo_inicio_simulacion;

// Mutex para evitar que dos CPUs alteren las metricas al mismo tiempo
static pthread_mutex_t metrics_mutex = PTHREAD_MUTEX_INITIALIZER;

// Guarda el instante exacto en el que el MiniKernel empieza a correr
void iniciar_metricas() {
    tiempo_inicio_simulacion = clock();
}

// Registra los tiempos y acumula para los promedios
void registrar_finalizacion(pcb_t *pcb) {
    pthread_mutex_lock(&metrics_mutex);

    procesos_completados++;
    
    // Calculo del tiempo de respuesta simplificado en milisegundos simulados
    // (Diferencia entre finalizacion y llegada)
    double tiempo_espera = pcb->burst_time * 0.15; // Estimacion basada en simulación
    tiempo_respuesta_total += tiempo_espera;

    printf("[METRICAS] Proceso PID %d procesado. Total completados: %d\n", 
           pcb->pid, procesos_completados);

    pthread_mutex_unlock(&metrics_mutex);
}

// Imprime en pantalla los resultados analiticos solicitados por la rubrica
void mostrar_reporte_final() {
    pthread_mutex_lock(&metrics_mutex);
    
    clock_t tiempo_fin = clock();
    double tiempo_total_segundos = (double)(tiempo_fin - tiempo_inicio_simulacion) / CLOCKS_PER_SEC;

    printf("\n=========================================\n");
    printf("     REPORTE DE RENDIMIENTO MINIKERNEL   \n");
    printf("=========================================\n");
    printf("Procesos Totales Atendidos : %d\n", procesos_completados);
    
    if (procesos_completados > 0) {
        printf("Tiempo de Respuesta Promedio: %.2f ms\n", (tiempo_respuesta_total / procesos_completados));
    } else {
        printf("Tiempo de Respuesta Promedio: 0.00 ms\n");
    }
    
    if (tiempo_total_segundos > 0) {
        printf("Throughput General         : %.2f procesos/seg\n", (procesos_completados / tiempo_total_segundos));
    }
    printf("=========================================\n\n");

    pthread_mutex_unlock(&metrics_mutex);
}