#include <stdio.h>
#include <unistd.h>
#include <string.h>
int main() 
{
    int fd[2];                   
    char message[] = "Hello from Parent Process";
    char buffer[50];        
    pipe(fd);
    pid_t pid = fork();
    if (pid < 0) 
    {
        perror("Fork Failed");
        return 1;
    }
    if (pid > 0) 
    {
        close(fd[0]); 
        write(fd[1], message, strlen(message) + 1); 
        printf("Parent Sent Message: %s\n", message);
        close(fd[1]);  
    } 
    else 
    {
        close(fd[1]);  
        read(fd[0], buffer, sizeof(buffer));
        printf("Child Received Message: %s\n", buffer);
        close(fd[0]);  
    }
    return 0;
}