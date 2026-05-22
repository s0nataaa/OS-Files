#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define SHM_SIZE 1024

int main(int argc, char *argv[]) {
    key_t key;
    int shmid, mode;
    char *data;

    if(argc > 2) {
        fprintf(stderr, "usage: ./shmdemo <data string>\n");
    exit(1);
    }
    key = ftok("shmdemo.c", 'B');

    shmid=shmget(key,SHM_SIZE,0644 | IPC_CREAT);
    data = (char*)shmat(shmid, (void *)0,0);

    if(argc == 2) {
        printf("write: \"%s\"\n", data);

        shmdt(data);
        return 0;
    }
}