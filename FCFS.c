#include <stdio.h>
struct process
{
    int id;
    int at;
    int bt;
    int ct;
    int wt;
    int tat;
};
int main()
{
    int n;
    printf("Enter the number of process");
    scanf("%d",&n);
    struct process p[n];
    for(int i=0;i<n;i++)
    {
        p[i].id=i+1;
        printf("Enter the Arrival time & Burst time of process %d",i+1);
        scanf("%d %d",&p[i].at,&p[i].bt);
    }
    for(int i=0;i<n-1;i++)
    {
        for(int j=0;i<n-i-1;j++)
        {
            if(p[j].at>p[j+1].at)
            {
                struct process temp=p[j];
                p[j]=p[j+1];
                p[j+1]=temp;
            }
        }
    }
    int time=0;
    double twt=0,ttat=0;
    for(int i=0;i<n;i++)
    {
        if(time<p[i].at)
        {
            time=p[i].at;
        }
        p[i].ct=time+p[i].bt;
        time=p[i].ct;
        p[i].tat=p[i].ct-p[i].at;
        p[i].wt=p[i].tat-p[i].bt;
        twt+=p[i].wt;
        ttat+=p[i].tat;
    }
    printf("\nID\tAT\tBT\tCT\tTAT\tWT\n");
    for(int i=0;i<n;i++)
    {
        printf("%d\t%d\t%d\t%d\t%d\t%d\n",p[i].id,p[i].at,p[i].bt,p[i].ct,p[i].tat,p[i].wt);
    }
    printf("AVG TAT= %f\n",ttat/n);
    printf("AVG WT= %f\n",twt/n);
    return 0;
}