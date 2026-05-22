#include <stdio.h>
#include <stdlib.h>

char *b;
char *c;
typedef struct {
    char *arry;
} t_mystruct;

void fun1()
{
    char *b;
    t_mystruct *d;
    b = (char *) malloc(100*sizeof(char));
    c = (char *) malloc(100*sizeof(char));
    c++;
    d = (t_mystruct *) malloc(sizeof(t_mystruct));
    d->arry = (char *) malloc(100*sizeof(char));
}

int main()
{
    fun1();
    b = (char *) malloc(100*sizeof(char));
}