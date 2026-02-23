#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/msg.h>

#include "prodcons.h"

void Produttore(MonitorBufferSingolo * m, int id_coda);
void Consumatore(MonitorBufferSingolo * m, int id_coda);

int main() {

    /* TBD: Allocare l'oggetto MonitorBufferSingolo in memoria condivisa */

    int id_monitor_buf_singolo = shmget(IPC_PRIVATE, sizeof(MonitorBufferSingolo), IPC_CREAT | 0664);
    if(id_monitor_buf_singolo < 0){
        perror("errore msgget");
        exit(1);
    }

    MonitorBufferSingolo * m = (MonitorBufferSingolo *) shmat(id_monitor_buf_singolo, NULL, 0);
    if (m == (void *)-1){
        perror("errore shmat");
        exit(1);
    }
    

    /* TBD: Inizializzare l'oggetto MonitorBufferSingolo */

    init_monitor_buffer_singolo(m);

    /* TBD: Allocare una coda di messaggi */

    int id_coda = msgget(IPC_PRIVATE, IPC_CREAT | 0664);

    if(id_coda < 0){
        perror("errore msgget");
        exit(1);
    }


    /* TBD: Creare un processo figlio, che esegua la funzione "Produttore()" */

    pid_t pid_prod = fork();

    if(pid_prod == 0){
        Produttore(m, id_coda);
        exit(0);
    }else if(pid_prod < 0){
        perror("errore fork");
        exit(1);
    }

    /* TBD: Creare un processo figlio, che esegua la funzione "Consumatore()" */

    pid_t pid_cons = fork();

    if(pid_cons == 0){
        Consumatore(m, id_coda);
        exit(0);
    }else if(pid_cons < 0){
        perror("errore fork");
        exit(1);
    }


    /* TBD: Attendere la terminazione dei processi figli */

    int status;

    for(int i=0; i<2; i++){
        wait(&status);
    }


    /* TBD: Deallocare l'oggetto monitor */

    remove_monitor_buffer_singolo(m);
    shmdt(m);
    shmctl(id_monitor_buf_singolo, IPC_RMID, NULL);

    /* TBD: Deallocare la coda di messaggi */

    msgctl(id_coda, IPC_RMID, NULL);

    return 0;
}


void Produttore(MonitorBufferSingolo * m, int id_coda) {

    int numero_elementi = rand() % 10;

    printf("[PRODUTTORE] Totale elementi da inviare: %d\n", numero_elementi);

    /* TBD: Effettuare una produzione su MonitorBufferSingolo con
            la funzione "produzione_buffer_singolo", inserendo "numero_elementi"
     */
 
    produzione_buffer_singolo(m, numero_elementi);

    messaggio msg;
    msg.mtype = 1;
     
    for(int i=0; i<numero_elementi; i++) {
    
        sleep(1);

        int val = rand() % 10;

        printf("[PRODUTTORE] Invio del valore: %d\n", val);


        /* TBD: Inviare il valore "val" tramite la coda di messaggi */
        msg.valore = val;
        int err;

        err = msgsnd(id_coda, &msg, sizeof(messaggio) - sizeof(long), 0);
        if(err < 0){
            perror("errore msgsnd");
            exit(1);
        }


    }
}

void Consumatore(MonitorBufferSingolo * m, int id_coda) {

    /* TBD: Effettuare una consumazione su MonitorBufferSingolo con
            la funzione "consumazione_buffer_singolo", prelevando "numero_elementi"
     */


    int numero_elementi = consumazione_buffer_singolo(m);

    printf("[CONSUMATORE] Totale elementi da ricevere: %d\n", numero_elementi);

    messaggio msg;

    for(int i=0; i<numero_elementi; i++) {

        /* TBD: Ricevere il valore "val" tramite la coda di messaggi */
        int err;

        err = msgrcv(id_coda, &msg, sizeof(messaggio) - sizeof(long), 1, 0);
        if(err < 0){
            perror("errore msgrcv");
            exit(1);
        }

        int val = msg.valore;

        printf("[CONSUMATORE] Ricezione del valore: %d\n", val);
    }
}
