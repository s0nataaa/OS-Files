#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>

#define NITERS 100000000
#define SEM1_NAME "/sem_mutex_1"
#define SEM2_NAME "/sem_mutex_2"

sem_t *sem_1;
sem_t *sem_2;
void *thread_1(void *arg);
void *thread_2(void *arg);

int main()
{
    pthread_t tid1, tid2;

    sem_unlink(SEM1_NAME);
    sem_unlink(SEM2_NAME);
    sem_1 = sem_open(SEM1_NAME, O_CREAT | O_EXCL, 0644, 1);
    sem_2 = sem_open(SEM2_NAME, O_CREAT | O_EXCL, 0644, 1);

    if (sem_1 == SEM_FAILED || sem_2 == SEM_FAILED) {
        perror("sem_open failed");
        exit(1);
    }

    pthread_create(&tid1, NULL, thread_1, NULL);
    pthread_create(&tid2, NULL, thread_2, NULL);
    pthread_join(tid1, NULL);
    pthread_join(tid2, NULL);

    /* Cleanup */
    sem_close(sem_1);
    sem_close(sem_2);
    sem_unlink(SEM1_NAME);
    sem_unlink(SEM2_NAME);

    return 0;
}

void *thread_1(void *arg)
{
    int i;

    for (i=0; i<NITERS; i++)
    {
        sem_wait(sem_1);
        sem_wait(sem_2);
        printf("Thread 1 \n");
        sem_post(sem_2);
        sem_post(sem_1);
    }
    return NULL;
}

void *thread_2(void *arg)
{
    int i;

    for (i=0; i<NITERS; i++)
    {
        sem_wait(sem_1);
        sem_wait(sem_2);
        printf("Thread 2 \n");
        sem_post(sem_2);
        sem_post(sem_1);
    }
    return NULL;
}