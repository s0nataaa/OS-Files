#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#define MAX_ENTRIES 1024

int cmp_name(const void *a, const void *b) {
    const struct dirent *da = *(const struct dirent **)a;
    const struct dirent *db = *(const struct dirent **)b;
    return strcmp(da->d_name, db->d_name);
}

int main(int argc, char *argv[]) {
    DIR *dirp;
    struct dirent *direntp;
    struct dirent *entries[MAX_ENTRIES];
    struct stat sb;
    char filepath[1024];
    int count = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s directory_name\n", argv[0]);
        return 1;
    }

    if ((dirp = opendir(argv[1])) == NULL) {
        perror("Failed to open directory");
        return 1;
    }

    /* Read and copy each dirent to preserve data across readdir() calls */
    while ((direntp = readdir(dirp)) != NULL) {
        /* Skip . and .. */
        if (strcmp(direntp->d_name, ".") == 0 || strcmp(direntp->d_name, "..") == 0)
            continue;

        if (count >= MAX_ENTRIES) {
            fprintf(stderr, "Warning: too many entries, truncating at %d\n", MAX_ENTRIES);
            break;
        }

        /* Copy the dirent struct since memory is overwritten by next readdir() */
        entries[count] = malloc(sizeof(struct dirent));
        if (entries[count] == NULL) {
            perror("malloc failed");
            break;
        }
        *entries[count] = *direntp;  /* struct copy */
        count++;
    }

    while ((closedir(dirp) == -1) && (errno == EINTR));

    /* Sort entries alphabetically by name */
    qsort(entries, count, sizeof(struct dirent *), cmp_name);

    /* Print header */
    printf("%-10s  %-12s  %s\n", "Inode", "Size(B)", "Name");
    printf("%-10s  %-12s  %s\n", "---------", "-----------", "----");

    /* Print each entry */
    for (int i = 0; i < count; i++) {
        snprintf(filepath, sizeof(filepath), "%s/%s", argv[1], entries[i]->d_name);

        if (stat(filepath, &sb) == -1) {
            printf("%-10lu  %-12s  %s\n",
                (unsigned long)entries[i]->d_ino, "?", entries[i]->d_name);
        } else {
            printf("%-10lu  %-12lld  %s\n",
                (unsigned long)entries[i]->d_ino,
                (long long)sb.st_size,
                entries[i]->d_name);
        }

        free(entries[i]);
    }

    return 0;
}