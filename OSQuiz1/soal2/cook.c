#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

#define MAX_RECORDS 30
#define SHM_KEY     0x1234
#define SEM_KEY     0x5678

#define SEM_MUTEX   0
#define SEM_FULL    1
#define SEM_EMPTY   2

typedef struct {
    int total_orders;
    int in_record;
    int total_cooked;
} SharedData;

void sem_wait_op(int semid, int sem_num) {
    struct sembuf op = {sem_num, -1, 0};
    semop(semid, &op, 1);
}

void sem_signal_op(int semid, int sem_num) {
    struct sembuf op = {sem_num, 1, 0};
    semop(semid, &op, 1);
}

int main() {
    srand(time(NULL) ^ getpid());

    int shmid = shmget(SHM_KEY, sizeof(SharedData), 0666);
    if (shmid < 0) { perror("shmget gagal - jalankan order.c dulu"); exit(EXIT_FAILURE); }

    SharedData *data = (SharedData *)shmat(shmid, NULL, 0);
    if (data == (SharedData *)-1) { perror("shmat gagal"); exit(EXIT_FAILURE); }

    int semid = semget(SEM_KEY, 3, 0666);
    if (semid < 0) { perror("semget gagal - jalankan order.c dulu"); exit(EXIT_FAILURE); }

    printf("=== PROGRAM COOK ===\n");
    printf("Menunggu pesanan masuk...\n\n");

    while (1) {
        sem_wait_op(semid, SEM_FULL);   
        sem_wait_op(semid, SEM_MUTEX);  

        data->in_record--;
        data->total_cooked++;

        int order_num  = data->total_cooked;
        int in_rec     = data->in_record;
        int total_ord  = data->total_orders;

        sem_signal_op(semid, SEM_MUTEX); 
        sem_signal_op(semid, SEM_EMPTY); 

        int cook_time = (rand() % 7) + 1; 
        printf("[COOK] Memasak pesanan #%d (%d detik) | Catatan: %d/%d | Total pesanan: %d\n",
            order_num, cook_time, in_rec, MAX_RECORDS, total_ord);
        fflush(stdout);

        sleep(cook_time);

        printf("[COOK] Pesanan #%d selesai! | Total dimasak: %d\n",
            order_num, data->total_cooked);
        fflush(stdout);
    }

    shmdt(data);
    return 0;
}