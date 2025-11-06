/* file: page_fifo.c */
#include <stdio.h>

int main() {
    int pages[] = {1,2,3,4,1,2,5,1,2,3,4,5};
    int n = sizeof(pages)/sizeof(pages[0]);
    int frames = 3;
    int f[10], i, j, k, found, pointer = 0, page_faults = 0;

    for (i = 0; i < frames; i++) f[i] = -1;

    for (i = 0; i < n; i++) {
        found = 0;
        for (j = 0; j < frames; j++) if (f[j] == pages[i]) { found = 1; break; }
        if (!found) {
            f[pointer] = pages[i];
            pointer = (pointer + 1) % frames;
            page_faults++;
        }
        printf("After request %d: ", pages[i]);
        for (k = 0; k < frames; k++) printf("%d ", f[k]);
        printf("\n");
    }
    printf("FIFO Page Faults = %d\n", page_faults);
    return 0;
}

