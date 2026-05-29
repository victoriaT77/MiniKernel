#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "pcb.h"
#include "queue.h"

int main() {
    printf("        PRUEBAS UNITARIAS DE LA COLA (QUEUE SECUENCIAL)       \n\n");

    //cola vacia
    queue_t *test_queue = create_queue();
    assert(test_queue != NULL);
    assert(is_empty(test_queue) == 1);
    printf("Cola creada e identificada como vacia.\n");

    // Fabricar 3 PCBs de prueba con datos conocidos
    pcb_t *p1 = (pcb_t*)malloc(sizeof(pcb_t));
    p1->pid = 101; p1->burst_time = 50; p1->remaining_time = 50;

    pcb_t *p2 = (pcb_t*)malloc(sizeof(pcb_t));
    p2->pid = 102; p2->burst_time = 30; p2->remaining_time = 30;

    pcb_t *p3 = (pcb_t*)malloc(sizeof(pcb_t));
    p3->pid = 103; p3->burst_time = 80; p3->remaining_time = 80;

    // Probar la insercion (Push)
    printf("  Encolando procesos PID: 101, 102, 103...\n");
    queue_push(test_queue, p1);
    assert(is_empty(test_queue) == 0);
    queue_push(test_queue, p2);
    queue_push(test_queue, p3);
    printf("   Procesos insertados. La cola ya no esta vacia.\n");

    //    Probar la extraccion (Pop) y verificar el orden FIFO (First In, First Out)
    printf("    Extrayendo y verificando el orden de llegada...\n");
    
    pcb_t *out1 = queue_pop(test_queue);
    printf("  -> Extraido PID: %d (Esperado: 101)\n", out1->pid);
    assert(out1->pid == 101);

    pcb_t *out2 = queue_pop(test_queue);
    printf("  -> Extraido PID: %d (Esperado: 102)\n", out2->pid);
    assert(out2->pid == 102);

    pcb_t *out3 = queue_pop(test_queue);
    printf("  -> Extraido PID: %d (Esperado: 103)\n", out3->pid);
    assert(out3->pid == 103);

    // 5. Verificar que la cola haya quedado limpia y vacia al final
    assert(is_empty(test_queue) == 1);
    printf("n     Todos los procesos mantuvieron su integridad de datos.\n");

    // Liberar la memoriade prueba
    free(out1);
    free(out2);
    free(out3);
    free(test_queue);

    printf("\n       ¡TODAS LAS PRUEBAS UNITARIAS PASARON!      \n");
    return 0;
}