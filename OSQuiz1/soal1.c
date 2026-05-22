#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <ctype.h>

void toUpperCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

int main() {
    char input[256];
    pid_t pid_b, pid_c, pid_d;

    printf("Process A (PID: %d, Parent PID: %d): Masukkan kalimat: ", getpid(), getppid());
    fflush(stdout);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    pid_b = fork();

    if (pid_b < 0) {
        perror("Fork B gagal");
        exit(EXIT_FAILURE);
    }

    if (pid_b == 0) {
        pid_d = fork();

        if (pid_d < 0) {
            perror("Fork D gagal");
            exit(EXIT_FAILURE);
        }

        if (pid_d == 0) {
            printf("Process D: #PID %d #Parent_PID %d : %s\n", getpid(), getppid(), input);
            fflush(stdout);
            exit(EXIT_SUCCESS);
        } else {
            wait(NULL);
            printf("Process B: #PID %d #Parent_PID %d : %s\n", getpid(), getppid(), input);
            fflush(stdout);
            exit(EXIT_SUCCESS);
        }

    } else {
        pid_c = fork();

        if (pid_c < 0) {
            perror("Fork C gagal");
            exit(EXIT_FAILURE);
        }

        if (pid_c == 0) {
            char upper_input[256];
            strcpy(upper_input, input);
            toUpperCase(upper_input);
            printf("Process C: #PID %d #Parent_PID %d : %s\n", getpid(), getppid(), upper_input);
            fflush(stdout);
            exit(EXIT_SUCCESS);
        } else {
            waitpid(pid_b, NULL, 0);
            waitpid(pid_c, NULL, 0);
            printf("Process A: #PID %d #Parent_PID %d : %s\n", getpid(), getppid(), input);
            fflush(stdout);
        }
    }

    return 0;
}