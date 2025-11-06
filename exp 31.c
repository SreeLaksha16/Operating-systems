#include <stdio.h>

int main() {
    int pages[30], frames[10];
    int n, f, i, j, k = 0, pageFaults = 0, found;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string: ");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize all frames to -1
    for (i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\t\tPage Fault\n");
    printf("----------------------------------\n");

    for (i = 0; i < n; i++) {
        found = 0;

        // Check if page is already in a frame
        for (j = 0; j < f; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }

        // If page not found, replace using FIFO
        if (!found) {
            frames[k] = pages[i];
            k = (k + 1) % f;
            pageFaults++;
        }

        // Print current frame contents
        printf("%d\t", pages[i]);
        for (j = 0; j < f; j++) {
            if (frames[j] != -1)
                printf("%d ", frames[j]);
            else
                printf("- ");
        }

        if (!found)
            printf("\t\tYes");
        else
            printf("\t\tNo");

        printf("\n");
    }

    printf("----------------------------------\n");
    printf("Total Page Faults = %d\n", pageFaults);

    return 0;
}

