#include <stdio.h>

#include "prodcons.h"


void init_monitor_buffer_singolo(MonitorBufferSingolo * b) {

    /* TBD: Inizializzare il monitor */
    init_monitor(&(b->m), 2);

    b->buffer = 0;
    b->stato_buffer = VUOTO;

}

void produzione_buffer_singolo(MonitorBufferSingolo * b, int val) {

    /* TBD: Completare la produzione sul buffer singolo con sincronizzazione */
    enter_monitor(&(b->m));

    if(b->stato_buffer == PIENO){
        wait_condition(&(b->m), VARCOND_PRODUTTORI);
    }

    b->buffer = val;
    b->stato_buffer = PIENO;

    signal_condition(&(b->m), VARCOND_CONSUMATORI);
    leave_monitor(&(b->m));

}

int consumazione_buffer_singolo(MonitorBufferSingolo * b) {

    /* TBD: Completare la consumazione dal buffer singolo con sincronizzazione */

    enter_monitor(&(b->m));

    if(b->stato_buffer == VUOTO){
        wait_condition(&(b->m), VARCOND_CONSUMATORI);
    }

    int val;
    val = b->buffer;
    b->stato_buffer = VUOTO;

    signal_condition(&(b->m), VARCOND_PRODUTTORI);
    leave_monitor(&(b->m));

    return val;
}

void remove_monitor_buffer_singolo(MonitorBufferSingolo * b) {

    /* TBD: Disattivare l'oggetto monitor */

    remove_monitor(&(b->m));

}