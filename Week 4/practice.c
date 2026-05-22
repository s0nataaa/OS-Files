#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>

#define PIPE_AB "pipeAB"
#define PIPE_BC "pipeBC"
#define PIPE_CA "pipeCA"
#define MSG_SIZE 256

void create_fifos() {
    mkfifo(PIPE_AB, 0666);
    mkfifo(PIPE_BC, 0666);
    mkfifo(PIPE_CA, 0666);
}

void delete_fifos() {
    unlink(PIPE_AB);
    unlink(PIPE_BC);
    unlink(PIPE_CA);
}

int main() {
    create_fifos();

    pid_t pidB, pidC;
    char message[MSG_SIZE];
    int fd;

    pidB = fork();

    if (pidB < 0) {
        perror("fork B failed");
        exit(1);
    }

    if (pidB == 0) {
        char buf[MSG_SIZE];

        fd = open(PIPE_AB, O_RDONLY);
        read(fd, buf, MSG_SIZE);
        close(fd);

        printf("Child B %d read : %s\n", getpid(), buf);
        printf("Child B is passing the message to pipeBC\n\n");
        fflush(stdout);

        fd = open(PIPE_BC, O_WRONLY);
        write(fd, buf, strlen(buf) + 1);
        close(fd);

        printf("Child B is exitting, buhbye!\n\n");
        fflush(stdout);
        exit(0);
    }

    pidC = fork();

    if (pidC < 0) {
        perror("fork C failed");
        exit(1);
    }

    if (pidC == 0) {
        char buf[MSG_SIZE];

        fd = open(PIPE_BC, O_RDONLY);
        read(fd, buf, MSG_SIZE);
        close(fd);

        printf("Child C %d read : %s\n", getpid(), buf);
        fflush(stdout);

        fd = open(PIPE_CA, O_WRONLY);
        write(fd, buf, strlen(buf) + 1);
        close(fd);

        printf("Child C is passing the message to pipeCA\n\n");
        fflush(stdout);

        printf("Child C is exitting, buhbye!\n\n");
        fflush(stdout);
        exit(0);
    }

    pid_t pidA = getpid();
    snprintf(message, MSG_SIZE, "This is a message from parent A %d!", pidA);

    printf("Sending a message from parent A %d to pipe AB\n\n", pidA);
    fflush(stdout);

    fd = open(PIPE_AB, O_WRONLY);
    write(fd, message, strlen(message) + 1);
    close(fd);

    char echo[MSG_SIZE];
    fd = open(PIPE_CA, O_RDONLY);
    read(fd, echo, MSG_SIZE);
    close(fd);

    printf("A reads : %s\n\n", echo);
    fflush(stdout);

    waitpid(pidB, NULL, 0);
    waitpid(pidC, NULL, 0);

    printf("Process A is exiting, buhbye!\n");
    fflush(stdout);

    delete_fifos();
    return 0;
}