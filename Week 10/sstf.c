#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <unistd.h>
#include <math.h>

#define MAXREQ 50
#define MIN_VOL 0
#define MAX_VOL 199

int mainMenu() {
    int choice;
    while (1) {
        printf("Choose Which Action to Perform\n");
        printf("1. SSTF Disk Scheduling\n");
        printf("2. Scan/Elevator Disk Scheduling\n");
        printf("0. Quit Program\n");
        printf("Your Choice: ");
        scanf("%d", &choice);
        if (choice == 0 || choice == 1 || choice == 2) {
            return choice;
        } else {
            system("clear");
            printf("The number you have chosen does not correspond to any menu option...\n");
            printf("Try again...\n");
        }
    }
}

void DiskSched_input(int reqList[], int *numOfRequests) {
    int i, nr;
    system("clear");
    printf("Disk Scheduling Simulation\n");
    printf("Insert the Amount of Requests: ");
    scanf("%d", &nr);
    if (nr < 1 || nr > MAXREQ) {
        printf("Num of requests is not valid\n"); 
        exit(2);
    }
    *numOfRequests = nr;
    for (i = 0; i < nr; i++) {
        printf("Position of Request %d: ", i);
        scanf("%d", &reqList[i]);
        if (reqList[i] < MIN_VOL || reqList[i] > MAX_VOL) {
            printf("Vol/Track request is out of range\n"); 
            exit(2);
        }
    }
    system("clear");
    printf("Seek Sequence:\n(");
    for (i = 0; i < nr; i++) {
        if (i == nr - 1) {
            printf("%d)\n", reqList[i]);
        } else {
            printf("%d, ", reqList[i]);
        }
    }
}

void DiskSched_SSTF(int reqList[], int numOfRequests) {
    int dist = 0, step, head, i, min_idx = 0, min = INT_MAX;
    int j, flag[MAXREQ] = {0}, move[MAXREQ + 1];

    printf("Insert the Starting Head Position: ");
    scanf("%d", &head);
    move[0] = head;

    for (j = 0; j < numOfRequests; j++) {
        for (i = 0; i < numOfRequests; i++) {
            if (flag[i]) continue;
            step = abs(head - reqList[i]);
            if (step < min) {
                min = step;
                min_idx = i;
            }
        }
        dist += min;
        head = reqList[min_idx];
        flag[min_idx] = 1;
        move[j + 1] = head;
        min = INT_MAX;
    }

    printf("Move Sequence:\n(");
    for (i = 0; i < numOfRequests + 1; i++) {
        if (i == numOfRequests) {
            printf("%d)\n", move[i]);
        } else {
            printf("%d, ", move[i]);
        }
    }
    printf("Total movement: %d\n", dist);
    printf("\nEnter Any Character to Continue to the Home Screen...\n");
    getchar(); getchar();
    system("clear");
}

void DiskSched_SCAN(int reqList[], int numOfRequests) {
    int head, direction, i, j, temp, dist = 0;
    int queue[MAXREQ + 2];
    int q_size = 0;

    printf("Pilih arah pertama untuk SCAN\n");
    printf("0. Kanan 1. Kiri\n");
    scanf("%d", &direction);

    printf("Insert the starting head pos: ");
    scanf("%d", &head);

    for (i = 0; i < numOfRequests; i++)
        queue[q_size++] = reqList[i];
    queue[q_size++] = (direction == 0) ? MAX_VOL : MIN_VOL;

    for (i = 0; i < q_size - 1; i++)
        for (j = i + 1; j < q_size; j++)
            if (queue[i] > queue[j]) {
                temp = queue[i]; queue[i] = queue[j]; queue[j] = temp;
            }

    int head_idx = 0;
    for (i = 0; i < q_size; i++)
        if (queue[i] >= head) { head_idx = i; break; }

    printf("starting before index %d\n", head_idx);

    // Build move array
    int move[MAXREQ + 2];
    int m = 0;
    move[m++] = head;

    if (direction == 1) { 
        printf("=== yg ke kiri dulu ===\n");
        printf("head start (ke kiri) : %d\n", head);
        for (i = head_idx - 1; i >= 0; i--) {
            int step = abs(move[m-1] - queue[i]);
            dist += step;
            move[m++] = queue[i];
            printf("head : %d\n", queue[i]);
            printf("curr dist %d (+%d)\n\n", dist, step);
        }
        printf("=== terus ke kanan ===\n");
        printf("headIndex : %d\n", head_idx);
        printf("head start (ke kanan): %d\n", move[m-1]);
        for (i = head_idx; i < q_size; i++) {
            int step = abs(move[m-1] - queue[i]);
            dist += step;
            move[m++] = queue[i];
            printf("head : %d\n", queue[i]);
            printf("curr dist %d (+%d)\n\n", dist, step);
        }
    } else { 
        printf("=== yg ke kanan dulu ===\n");
        printf("head start (ke kanan): %d\n", head);
        for (i = head_idx; i < q_size; i++) {
            int step = abs(move[m-1] - queue[i]);
            dist += step;
            move[m++] = queue[i];
            printf("head : %d\n", queue[i]);
            printf("curr dist %d (+%d)\n\n", dist, step);
        }
        printf("=== terus ke kiri ===\n");
        printf("head start (ke kiri) : %d\n", move[m-1]);
        for (i = head_idx - 1; i >= 0; i--) {
            int step = abs(move[m-1] - queue[i]);
            dist += step;
            move[m++] = queue[i];
            printf("head : %d\n", queue[i]);
            printf("curr dist %d (+%d)\n\n", dist, step);
        }
    }

    printf("Move seq:\n{");
    for (i = 0; i < m; i++)
        printf("%d%s", move[i], (i == m - 1) ? "}\n" : ", ");

    printf("\nEnter any character to continue to the home screen...\n");
    getchar(); getchar();
    system("clear");
}

int main() {
    int choice;
    int numOfRequests;
    int reqList[MAXREQ];

    while (1) {
        system("clear");
        choice = mainMenu();
        if (choice == 0) {
            printf("Bye Bye..., and have a nice day\n");
            break;
        } else if (choice == 1) {
            DiskSched_input(reqList, &numOfRequests);
            DiskSched_SSTF(reqList, numOfRequests);
        } else if (choice == 2) {
            DiskSched_input(reqList, &numOfRequests);
            DiskSched_SCAN(reqList, numOfRequests);
        }
    }
    return 0;
}
