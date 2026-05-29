#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#include "pcb.h"
#include "queue.h"
#include "cpu.h"
#include "metrics.h"

#define N_CPUS 3  // Numero de hilos de CPU simulados
#define QUANTUM 20  // Tiempo de Quantum asignado para Round Robin

// Estructura de argumentos compartidos para el generador
typedef struct {
    queue_t *ready_queue;
} gen_args_t;

// hilo generador de procesos 
void* process_generator(void *args) {
    gen_args_t *gen_info = (gen_args_t*)args;
    queue_t *q = gen_info->ready_queue;
    int pid_counter = 1;

    // Semilla para numeros aleatorios
    srand(time(NULL));

    printf("[GENERADOR]   Hilo iniciado correctamente.\n");

    //crear procesos simulados dinamicamente
    while (pid_counter <= 15) { // Limitado a 15 procesos para la prueba
        // Duerme un tiempo aleatorio (entre 100 y 500 milisegundos)
        usleep((rand() % 400 + 100) * 1000);

        // Crea y aloja espacio para un nuevo proceso (PCB)
        pcb_t *new_pcb = (pcb_t*)malloc(sizeof(pcb_t));

        // Asigna atributos aleatorios al PCB
        new_pcb->pid = pid_counter++;
        new_pcb->burst_time = rand() % 80 + 20; // burst_time entre 20 y 100 ms
        new_pcb->remaining_time = new_pcb->burst_time;
        new_pcb->priority = rand() % 5 + 1;
        new_pcb->arrival_time = rand() % 10;
        new_pcb->state = 0; //Listo

        printf("[GENERADOR] Nuevo Proceso Creado -> PID %d (Burst: %d ms)\n", 
               new_pcb->pid, new_pcb->burst_time);

        // Inserta el proceso de manera segura en la cola de listos
        queue_push(q, new_pcb);
    }

    printf("[GENERADOR] Se ha alcanzado el limite de procesos generados.\n");
    return NULL;
}


int main() {
    printf("--------------------INICIANDO SIMULACION DE MINIKERNEL--------------------------\n\n");

    // Inicializar metricas y estructuras globales
    iniciar_metricas();
    queue_t *ready_queue = create_queue();

    // Declaracion de los identificadores de hilos
    pthread_t generator_thread;
    pthread_t cpu_threads[N_CPUS];
    pthread_t metrics_thread;
    // Argumentos que se pasaran a los hilos correspondientes
    gen_args_t gen_args = { ready_queue };
    cpu_args_t cpu_args[N_CPUS];

    // Lanzar el hilo del Generador de Procesos
    pthread_create(&generator_thread, NULL, process_generator, &gen_args);

    // Lanzar los hilos de las CPUs Concurrentes
    for (int i = 0; i < N_CPUS; i++) {
        cpu_args[i].cpu_id = i + 1;
        cpu_args[i].ready_queue = ready_queue;
        cpu_args[i].quantum = QUANTUM;
        pthread_create(&cpu_threads[i], NULL, cpu_cycle, &cpu_args[i]);
    }

    // Esperar a que el generador termine su trabajo
    pthread_join(generator_thread, NULL);
    pthread_create(&metrics_thread, NULL, metrics_thread_func, NULL);
    // Dar una pequeña pausa de espera para que las CPUs vacien los ultimos procesos
    sleep(5);
    // Detener el hilo de monitoreo de metricas
    simulacion_activa = 0;  
    pthread_join(metrics_thread, NULL);
    
    // Mostrar las estadisticas finales del sistema de scheduling
    mostrar_reporte_final();

    printf("--------------------SIMULACION DE MINIKERNEL FINALIZADA--------------------\n");
    return 0;
}