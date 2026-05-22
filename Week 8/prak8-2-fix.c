#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int* increment() {
    int *x = (int *)malloc(sizeof(int) * 2); // allocate space for 2 ints
    if (x == NULL) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    x[0] = 0;
    x[1] = 0;

    for (int i = 0; i < 10; i++) {
        x[0] += 1;
        x[1] += 2;
    }
    return x;
}

char* swap() {
    char *a = (char *)malloc(50);
    char *b = (char *)malloc(50);
    char *c = (char *)malloc(50);

    if (!a || !b || !c) {
        printf("Memory allocation failed\n");
        exit(1);
    }

    strcpy(a, "string a");
    strcpy(b, "string b");

    printf("\nBefore:\n");
    printf("a = %s\n", a);
    printf("b = %s\n", b);

    strcpy(c, a);
    strcpy(a, b);
    strcpy(b, c);

    printf("\nAfter:\n");
    printf("a = %s\n", a);
    printf("b = %s\n", b);

    char *result = (char *)malloc(strlen(a) + 1);
    strcpy(result, a);

    free(a);
    free(b);
    free(c);

    return result; 
}

int main() {
    int *x = increment();
    printf("x0 = %d\n", x[0]);
    printf("x1 = %d\n", x[1]);

    char *y = swap();
    printf("Swapped result = %s\n", y);

    free(x); 
    free(y); 
    return 0;
}