#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    char my_write_str[] = "1234567890";
    char my_read_str[100];
    char my_filename[] = "dummy.txt";
    int my_file_descriptor, close_err;
    my_file_descriptor = open (my_filename, O_RDWR | O_CREAT | O_APPEND);
    write (my_file_descriptor, (void *) my_write_str, 10);
    fsync (my_file_descriptor);
    
    lseek (my_file_descriptor, 5, SEEK_SET);
    
    int bytes_read = read (my_file_descriptor, (void *) my_read_str, 10);
    if (bytes_read >= 0) {
        my_read_str[bytes_read] = '\0';
    }
    
    write(1, "String read = ", 14);
    write(1, my_read_str, bytes_read);
    write(1, ".\n", 2);
    close(my_file_descriptor);
    return 0;
}
