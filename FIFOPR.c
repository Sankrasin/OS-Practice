#include <stdio.h>
int main() 
{
    int pages[100], frames[10];
    int n, f, i, j, k, pageFaults = 0, next = 0;
    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter the page reference string: ");
    for(i = 0; i < n; i++)
        scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);
    for(i = 0; i < f; i++)
        frames[i] = -1;
    printf("\nPage\tFrames\t\tPage Fault\n");
    for(i = 0; i < n; i++) 
    {
        int page = pages[i];
        int found = 0;
        // Check if page is already in frames
        for(j = 0; j < f; j++) 
        {
            if(frames[j] == page) 
            {
                found = 1;
                break;
            }
        }
        if(!found)   // Page fault
        {
            frames[next] = page;     // Replace using FIFO
            next = (next + 1) % f;   // Move to next frame
            pageFaults++;
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                printf("%d ",frames[k]);
            printf("\tYes\n");
        }
        else         // No page fault
        {
            printf("%d\t", page);
            for(k = 0; k < f; k++)
                printf("%d ",frames[k]);
            printf("\tNo\n");
        }
    }
    printf("Total Page Faults = %d\n", pageFaults);
    return 0;
}