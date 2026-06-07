#include <stdio.h>
#include <unistd.h>
#include <string.h>
int main() 
{
    int p1[2], p2[2]; 
    pid_t pid;
    char parentMsg[] = "Hello Child";
    char childMsg[] = "Hello Parent";
    char buffer[50];
    pipe(p1);
    pipe(p2);
    pid = fork();
    if (pid > 0) 
    {
        close(p1[0]);
        close(p2[1]); 
        write(p1[1], parentMsg, strlen(parentMsg) + 1);
        read(p2[0], buffer, sizeof(buffer));
        printf("Parent Received: %s\n", buffer);
        close(p1[1]);
        close(p2[0]);
    } 
    else 
    {
        close(p1[1]); 
        close(p2[0]);
        read(p1[0], buffer, sizeof(buffer));
        printf("Child Received: %s\n", buffer);
        write(p2[1], childMsg, strlen(childMsg) + 1);
        close(p1[0]);
        close(p2[1]);
    }
    return 0;
}