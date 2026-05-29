#ifndef PCB_H
#define PCB_H

// Bloque de Control de Proceso (PCB)
typedef struct {
    int pid;          // Identificador unico del proceso
    int burst_time;  // Tiempo total de CPU requerido
    int remaining_time; // Tiempo que le falta por ejecutar
    int priority;     // Prioridad del proceso
    int arrival_time; // Tiempo en que llego el proceso
    int state;    // Estado del proceso ( 0=Listo, 1=Terminado)
} pcb_t;

#endif