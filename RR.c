#include <stdio.h>
struct process 
{
    int id;
    int bt;
    int rem;
    int ct;
    int wt;
    int tat;
};
int main() 
{
    int n, tq;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    struct process p[n];
    for (int i = 0; i < n; i++) 
    {
        p[i].id = i + 1;
        printf("Enter the Burst time of process %d: ", i + 1);
        scanf("%d", &p[i].bt);
        p[i].rem = p[i].bt; 
    }
    printf("Enter the Time Quantum: ");
    scanf("%d", &tq);
    int time = 0, completed = 0;
    double twt = 0, ttat = 0;
    while (completed < n) 
    {
        int alldone = 1; 
        for (int i = 0; i < n; i++) 
        {
            if (p[i].rem > 0) 
            {
                alldone = 0; 
                if (p[i].rem > tq) 
                {
                    time += tq;
                    p[i].rem -= tq;
                } 
                else 
                {
                    time += p[i].rem;
                    p[i].rem = 0;
                    p[i].ct = time;
                    p[i].tat = p[i].ct;
                    p[i].wt = p[i].tat - p[i].bt;
                    ttat += p[i].tat;
                    twt += p[i].wt;
                    completed++;
                }
            }
        }
        if (alldone) break;
    }
    printf("\nID\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", p[i].id, p[i].bt, p[i].ct, p[i].tat, p[i].wt);
    }
    printf("AVG TAT = %.2f\n", ttat / n);
    printf("AVG WT  = %.2f\n", twt / n);
    return 0;
}