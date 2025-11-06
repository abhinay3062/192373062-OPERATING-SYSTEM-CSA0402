#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int source_fd, dest_fd;
    ssize_t nread;
    char buffer[1024];

    const char *src = "os lab pgms.txt";
    const char *dest = "lab.txt";

    source_fd = open(src, O_RDONLY);
    dest_fd = open(dest, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (source_fd < 0 || dest_fd < 0) {
        perror("File error");
        exit(1);
    }

    while ((nread = read(source_fd, buffer, sizeof(buffer))) > 0)
        if (write(dest_fd, buffer, nread) != nread) {
            perror("Write error");
            exit(1);
        }

    if (nread < 0) perror("Read error");

    printf("File copied successfully!\n");

    close(source_fd);
    close(dest_fd);

    return 0;
}
