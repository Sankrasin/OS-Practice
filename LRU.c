#include <stdio.h>
int main()
{
    int pages[100], frames[10], counter[10];
    int n, f, time = 0, pageFaults = 0;
    int i, j, k, page, found, minIndex;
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
    printf("------------------------------------\n");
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
            minIndex = 0;
            for(j = 1; j < f; j++) 
            {
                if(frames[j] == -1)
                { 
                    minIndex = j; 
                    break; 
                }
                if(counter[j] < counter[minIndex])
                    minIndex = j;
            }
            frames[minIndex] = page;
            counter[minIndex] = ++time;
            pageFaults++;
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                printf("%s ", frames[k] == -1 ? "-" : (char [5]){frames[k]+'0',0});
            printf("\tYes\n");
        } 
        else 
        {
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                printf("%s ", frames[k] == -1 ? "-" : (char [5]){frames[k]+'0',0});
            printf("\tNo\n");
        }
    }
    printf("Total Page Faults = %d\n", pageFaults);
    return 0;
}