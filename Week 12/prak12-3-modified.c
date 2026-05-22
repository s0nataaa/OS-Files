#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <stdio.h>

void err_quit(char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int fdin;
    char *src;
    struct stat statbuf;
    off_t len;

    if(argc != 2){
        fprintf(stderr,"usage: %s <text file>\n",argv[0]); exit(0);
    }
    if((fdin = open(argv[1],O_RDWR)) < 0) err_quit("open");
    if((fstat(fdin, &statbuf)) < 0) err_quit("fstat");
    len=statbuf.st_size;
    if((src=mmap(0,len,PROT_READ | PROT_WRITE,MAP_SHARED, fdin, 0))==(void *)-1) err_quit("mmap");
    
    printf("Original contents:\n%s\n", src);
    
    off_t i, j;
    for(i = 0, j = len - 1; i < j; i++, j--) {
        char temp = src[i];
        src[i] = src[j];
        src[j] = temp;
    }
    
    printf("\nReversed contents:\n%s\n", src);
    close(fdin);
    munmap(src,len);
}
