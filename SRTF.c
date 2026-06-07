#include <stdio.h>
#include <limits.h>
struct process 
{
    int id;
    int at;
    int bt;
    int rt;  
    int ct;
    int wt;
    int tat;
    int done;
};
int main() 
{
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    struct process p[n];
    for(int i = 0; i < n; i++) 
    {
        p[i].id = i + 1;
        p[i].done = 0;
        printf("Enter Arrival Time & Burst Time of Process %d: ", i + 1);
        scanf("%d %d", &p[i].at, &p[i].bt);
        p[i].rt = p[i].bt;
    }
    int time = 0, completed = 0;
    double totalWT = 0, totalTAT = 0;
    while(completed < n) 
    {
        int idx = -1;
        int minRT = 1e9;
        for(int i = 0; i < n; i++) 
        {
            if(!p[i].done && p[i].at <= time && p[i].rt < minRT && p[i].rt > 0) 
            {
                minRT = p[i].rt;
                idx = i;
            }
        }
        if(idx == -1) 
        {
            time++;
        } 
        else 
        {
            p[idx].rt--; 
            time++;
            if(p[idx].rt == 0) 
            {
                p[idx].done = 1;
                p[idx].ct = time;
                p[idx].tat = p[idx].ct - p[idx].at;
                p[idx].wt = p[idx].tat - p[idx].bt;
                totalWT += p[idx].wt;
                totalTAT += p[idx].tat;
                completed++;
            }
        }
    }
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i = 0; i < n; i++) 
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].id, p[i].at, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
    printf("\nAverage Turnaround Time = %.2f", totalTAT / n);
    printf("\nAverage Waiting Time = %.2f\n", totalWT / n);
    return 0;
}