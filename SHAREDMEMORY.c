#include <stdio.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>
int main() 
{
    key_t key = ftok("shmfile", 65);
    int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
    pid_t pid = fork();
    if (pid > 0) 
    {
        char *str = (char*) shmat(shmid, NULL, 0);
        strcpy(str, "Hello from parent process");
        shmdt(str);
        sleep(1);
    } 
    else 
    {
        sleep(1);
        char *str = (char*) shmat(shmid, NULL, 0);
        printf("Message received: %s\n", str);
        shmdt(str);
        shmctl(shmid, IPC_RMID, NULL);
    }
    return 0;
}