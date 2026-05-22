#include <stdio.h>
#include <stdlib.h>

void lru(int pages[], int max_frames, int num_pages) {
    int *frames;
    int *time;
    int page_faults = 0;
    int counter = 0;

    frames = (int *)malloc(max_frames * sizeof(int));
    time = (int *)malloc(max_frames * sizeof(int));
    
    for (int i = 0; i < max_frames; i++) {
        frames[i] = -1;
        time[i] = 0;
    }

    for (int i = 0; i < num_pages; i++) {
        int current_page = pages[i];
        int found = 0;
        counter++; 

        for (int j = 0; j < max_frames; j++) {
            if (frames[j] == current_page) {
                found = 1;
                time[j] = counter; 
                break;
            }
        }

        if (!found) {
            int pos = -1;
            
            for (int j = 0; j < max_frames; j++) {
                if (frames[j] == -1) {
                    pos = j;
                    break;
                }
            }

            if (pos == -1) {
                int minimum = time[0];
                pos = 0;
                for (int j = 1; j < max_frames; j++) {
                    if (time[j] < minimum) {
                        minimum = time[j];
                        pos = j;
                    }
                }
            }

            frames[pos] = current_page;
            time[pos] = counter; 
            page_faults++;
        }

        printf("%d -> [", current_page);
        for (int j = 0; j < max_frames; j++) {
            if (frames[j] != -1) 
                printf(" %d ", frames[j]);
            else 
                printf(" - ");
        }
        printf("]");
        
        if (!found) printf(" PF");
        printf("\n");
    }

    printf("Total Page Faults: %d\n", page_faults);
    free(frames);
    free(time);
}

int main(int argc, char* argv[]) {
    if (argc != 4) {
        printf("Use: ./lru #frames #max_length string_file\n");
        exit(2);
    }

    int max_frames = atoi(argv[1]);
    int max_length = atoi(argv[2]);
    int *pageref_string = (int*) malloc(max_length * sizeof(int));
    FILE *fp = fopen(argv[3], "r");

    if (fp == NULL) {
        printf("File tidak ditemukan!\n");
        return 1;
    }

    int i = 0;
    while(fscanf(fp, "%d", &(pageref_string[i++])) != EOF);
    int n = i - 1;
    fclose(fp);

    lru(pageref_string, max_frames, n);

    free(pageref_string);
    return 0;
}