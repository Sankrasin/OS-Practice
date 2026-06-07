#include <stdio.h>
int main() 
{
    int pages[100], frames[10], counter[10];
    int n, f, time = 0, pageFaults = 0;
    int i, j, k, page, found, maxIndex;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter the page reference string: ");
    for(i = 0; i < n; i++)
        scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);
    for(i = 0; i < f; i++) 
    {
        frames[i] = -1;
        counter[i] = 0;
    }
    printf("\nPage\tFrames\t\tPage Fault\n");
    for(i = 0; i < n; i++)
    {
        page = pages[i];
        found = 0;
        for(j = 0; j < f; j++) 
        {
            if(frames[j] == page) 
            {
                found = 1;
                counter[j] = ++time;
                break;
            }
        }
        if(!found) 
        {
            maxIndex = 0;
            for(j = 1; j < f; j++) 
            {
                if(frames[j] == -1) 
                { 
                    maxIndex = j;
                    break;
                }
                if(counter[j] > counter[maxIndex])
                    maxIndex = j;
            }
            frames[maxIndex] = page;
            counter[maxIndex] = ++time;
            pageFaults++;
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                if(frames[k] == -1) printf("- ");
                else printf("%d ", frames[k]);
            printf("\tYes\n");

        } 
        else 
        {
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                if(frames[k] == -1) printf("- ");
                else printf("%d ", frames[k]);
            printf("\tNo\n");
        }
    }
    printf("Total Page Faults = %d\n", pageFaults);
    return 0;
}