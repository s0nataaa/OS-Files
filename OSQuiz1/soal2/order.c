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

union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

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

    int shmid = shmget(SHM_KEY, sizeof(SharedData), IPC_CREAT | 0666);
    if (shmid < 0) { perror("shmget gagal"); exit(EXIT_FAILURE); }

    SharedData *data = (SharedData *)shmat(shmid, NULL, 0);
    if (data == (SharedData *)-1) { perror("shmat gagal"); exit(EXIT_FAILURE); }

    int semid = semget(SEM_KEY, 3, IPC_CREAT | 0666);
    if (semid < 0) { perror("semget gagal"); exit(EXIT_FAILURE); }

    union semun arg;
    arg.val = 1;           semctl(semid, SEM_MUTEX, SETVAL, arg);
    arg.val = 0;           semctl(semid, SEM_FULL,  SETVAL, arg);
    arg.val = MAX_RECORDS; semctl(semid, SEM_EMPTY, SETVAL, arg);

    data->total_orders = 0;
    data->in_record    = 0;
    data->total_cooked = 0;

    printf("=== PROGRAM ORDER ===\n");
    printf("Kapasitas catatan manajemen: %d\n\n", MAX_RECORDS);

    while (1) {
        sleep((rand() % 5) + 1); 

        sem_wait_op(semid, SEM_EMPTY);  
        sem_wait_op(semid, SEM_MUTEX);  

        data->total_orders++;
        data->in_record++;

        printf("[ORDER] Pesanan #%d masuk | Catatan: %d/%d | Total dimasak: %d\n",
            data->total_orders, data->in_record, MAX_RECORDS, data->total_cooked);
        fflush(stdout);

        sem_signal_op(semid, SEM_MUTEX);
        sem_signal_op(semid, SEM_FULL);  
    }

    shmdt(data);
    return 0;
}