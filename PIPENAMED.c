#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/stat.h>
#include <fcntl.h>

int main() {
    char *fifo = "myfifo";
    mkfifo(fifo, 0666);
    if (fork()) 
    {
        int fd = open(fifo, O_WRONLY);
        write(fd, "Hello", 6);
        close(fd);
    } 
    else 
    {
        int fd = open(fifo, O_RDONLY);
        char buf[50];
        read(fd, buf, sizeof(buf));
        printf("Message received: %s\n", buf);
        close(fd);
    }
    return 0;
}