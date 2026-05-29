#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <pthread.h>
#include "metrics.h"

// detener el hilo de monitoreo
int simulacion_activa = 1;

static int procesos_completados = 0;
static double tiempo_espera_acumulado = 0.0;
static clock_t tiempo_inicio_simulacion;

// Mutex secundario para proteger el acceso concurrente a las variables de estadisticas
static pthread_mutex_t metrics_mutex = PTHREAD_MUTEX_INITIALIZER;

void iniciar_metricas() {
    tiempo_inicio_simulacion = clock();
}

void registrar_finalizacion(pcb_t *pcb) {
    pthread_mutex_lock(&metrics_mutex);

    procesos_completados++;
    
    // Tiempo de respuesta simulado basado en su tiempo de rafaga y retraso de cola
    double tiempo_respuesta = pcb->burst_time + (rand() % 15);
    tiempo_espera_acumulado += tiempo_respuesta;

    printf("[METRICAS] Proceso PID %d finalizado. Completados hasta ahora: %d\n", 
           pcb->pid, procesos_completados);

    pthread_mutex_unlock(&metrics_mutex);
}

// --- HILO DE METRICAS ---
void* metrics_thread_func(void *args) {
    (void)args; // Evitar advertencias del compilador por variable no usada
    printf("[HILO METRICAS] Monitoreo activo en segundo plano.\n");

    while (simulacion_activa) {
        // El hilo de monitoreo "duerme" 1 segundo de tiempo real entre reportes
        sleep(1);

        pthread_mutex_lock(&metrics_mutex);
        clock_t actual = clock();
        double tiempo_transcurrido = (double)(actual - tiempo_inicio_simulacion) / CLOCKS_PER_SEC;

        if (tiempo_transcurrido > 0) {
            double throughput_actual = (double)procesos_completados / tiempo_transcurrido;
            double respuesta_promedio = (procesos_completados > 0) ? (tiempo_espera_acumulado / procesos_completados) : 0;

            // Imprimir reporte de estado en tiempo real de forma asincrona
            printf("\n>>>            REPORTE EN TIEMPO REAL - HILO METRICAS        <<<\n");
            printf("  Procesos completados : %d\n", procesos_completados);
            printf("  Tiempo transcurrido  : %.2f seg\n", tiempo_transcurrido);
            printf("  Throughput actual    : %.2f procesos/seg\n", throughput_actual);
            printf("  T. Respuesta Promedio: %.2f ms\n", respuesta_promedio);
            printf("-------------------------------------------------\n\n");
        }
        pthread_mutex_unlock(&metrics_mutex);
    }

    printf("[HILO METRICAS] Monitoreo finalizado de manera segura.\n");
    return NULL;
}

void mostrar_reporte_final() {
    pthread_mutex_lock(&metrics_mutex);
    
    clock_t tiempo_fin = clock();
    double tiempo_total_segundos = (double)(tiempo_fin - tiempo_inicio_simulacion) / CLOCKS_PER_SEC;

    printf("-----------REPORTE FINAL DE RENDIMIENTO --------------\n");
    printf("Procesos Totales Atendidos : %d\n", procesos_completados);
    
    if (procesos_completados > 0) {
        printf("Tiempo de Respuesta Promedio: %.2f ms\n", (tiempo_espera_acumulado / procesos_completados));
    } else {
        printf("Tiempo de Respuesta Promedio: 0.00 ms\n");
    }
    
    if (tiempo_total_segundos > 0) {
        printf("Throughput Final           : %.2f procesos/seg\n", (procesos_completados / tiempo_total_segundos));
    }
    printf("------------------------------------------------------\n\n");

    pthread_mutex_unlock(&metrics_mutex);
}
