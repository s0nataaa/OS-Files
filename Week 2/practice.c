#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

void print_info(char name) {
    printf("Process %c, PID: %d, PPID: %d\n", name, getpid(), getppid());
}

int main() {
    pid_t pidB, pidC, pidD, pidE;
    int pipeB[2], pipeC[2], pipeD[2], pipeE[2];
    char buf;

    pipe(pipeB); pipe(pipeC); pipe(pipeD); pipe(pipeE);

    pidB = fork();
    if (pidB < 0) { perror("Fork B gagal"); exit(1); }

    if (pidB == 0) {
        close(pipeB[1]); 

        pidD = fork();
        if (pidD == 0) {
            close(pipeD[1]);
            read(pipeD[0], &buf, 1); 
            close(pipeD[0]);
            print_info('D');
            exit(0);
        }

        pidE = fork();
        if (pidE == 0) {
            close(pipeE[1]);
            read(pipeE[0], &buf, 1); 
            close(pipeE[0]);
            print_info('E');
            exit(0);
        }

        write(pipeD[1], "x", 1); close(pipeD[1]);
        write(pipeE[1], "x", 1); close(pipeE[1]);

        wait(NULL); 
        wait(NULL); 

        read(pipeB[0], &buf, 1);
        close(pipeB[0]);
        print_info('B');
        exit(0);

    } else {
        pidC = fork();
        if (pidC == 0) {
            close(pipeC[1]);
            read(pipeC[0], &buf, 1); 
            close(pipeC[0]);
            print_info('C');
            exit(0);
        }

        write(pipeC[1], "x", 1); close(pipeC[1]);

        write(pipeB[1], "x", 1); close(pipeB[1]);

        wait(NULL); 
        wait(NULL); 

        print_info('A');
    }

    return 0;
}