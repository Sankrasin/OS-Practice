#include <stdio.h>
struct process
{
    int id;
    int pri;
    int bt;
    int ct;
    int wt;
    int tat;
    int done;
};
int main()
{
    int n;
    printf("Enter the number of process:");
    scanf("%d",&n);
    struct process p[n];
    for(int i=0;i<n;i++)
    {
        p[i].id=i+1;
        p[i].done=0;
        printf("Enter the Priority & Burst time of process %d:",i+1);
        scanf("%d %d",&p[i].pri,&p[i].bt);
    }
    int time=0,completed=0;
    double twt=0,ttat=0;
    while(completed<n)
    {
        int idx=-1;
        int bestpri=1e9;
        for(int i=0;i<n;i++)
        {
            if(!p[i].done && p[i].pri<bestpri)
            {
                bestpri=p[i].pri;
                idx=i;
            }
        }
        p[idx].ct=time+p[idx].bt;
        p[idx].tat=p[idx].ct;
        p[idx].wt=p[idx].tat-p[idx].bt;
        twt+=p[idx].wt;
        ttat+=p[idx].tat;
        time=p[idx].ct;
        p[idx].done=1;
        completed++;
    }  
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;j<n-i-1;j++)
        {
            if(p[j].pri>p[j+1].pri)
            {
                struct process temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
    printf("\nID\tPRI\tBT\tCT\tTAT\tWT\n");
    for(int i=0;i<n;i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",p[i].id,p[i].pri,p[i].bt,p[i].ct,p[i].tat,p[i].wt);
    }
    printf("AVG TAT= %f\n",ttat/n);
    printf("AVG WT= %f\n",twt/n);
    return 0;
}