#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "cpu.h"
#include "metrics.h" // para registrar tiempos

void* cpu_cycle(void *args) {
    cpu_args_t *cpu_info = (cpu_args_t*)args;
    queue_t *q = cpu_info->ready_queue;
    int quantum = cpu_info->quantum;

    while (1) {
        // extraer un proceso de la cola 
        pcb_t *current_process = queue_pop(q);
        
        printf("[CPU %d] Ejecutando Proceso PID %d (Tiempo restante original: %d ms)\n", 
               cpu_info->cpu_id, current_process->pid, current_process->remaining_time);

        // determinar cuánto tiempo va a ejecutar en este turno (Round Robin)
        int time_to_execute;
        if (current_process->remaining_time > quantum) {
            time_to_execute = quantum;
        } else {
            time_to_execute = current_process->remaining_time;
        }

        
        usleep(time_to_execute * 1000); //Simular la ejecución en la CPU durmiendo el hilo (ms)
        current_process->remaining_time -= time_to_execute;//Actualizar el tiempo restante del proceso

        // Simular el Context Switch e intercambio de estados
        if (current_process->remaining_time > 0) {
            // El proceso no ha terminado, regresa al final de la cola de listos
            printf("[CPU %d] Fin de Quantum. Reencolando PID %d\n", cpu_info->cpu_id, current_process->pid);
            queue_push(q, current_process);
        } else {
            // El proceso ha terminado su ciclo de vida
            printf("[CPU %d] ¡Proceso PID %d FINALIZADO!\n", cpu_info->cpu_id, current_process->pid);
            
            // Aquí notificaremos al módulo de métricas el fin del proceso
            registrar_finalizacion(current_process);

            // Una vez procesado y fuera de las colas, liberamos su memoria de forma segura
            free(current_process);
        }

        // Pequeño descanso de la CPU para evitar saturar la consola de texto
        usleep(100000); 
    }

    return NULL;
}