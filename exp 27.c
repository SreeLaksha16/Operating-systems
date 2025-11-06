/* file: page_lru.c */
#include <stdio.h>

int main() {
    int pages[] = {1,2,3,4,1,2,5,1,2,3,4,5};
    int n = sizeof(pages)/sizeof(pages[0]);
    int frames = 3;
    int f[10], t[10]; /* frames and timestamps */
    int i, j, k, found, page_faults = 0, time = 0, min_idx;

    for (i = 0; i < frames; i++) { f[i] = -1; t[i] = 0; }

    for (i = 0; i < n; i++) {
        time++;
        found = 0;
        for (j = 0; j < frames; j++) if (f[j] == pages[i]) { found = 1; t[j] = time; break; }
        if (!found) {
            /* find empty */
            for (j = 0; j < frames; j++) if (f[j] == -1) break;
            if (j < frames) {
                f[j] = pages[i];
                t[j] = time;
            } else {
                min_idx = 0;
                for (k = 1; k < frames; k++) if (t[k] < t[min_idx]) min_idx = k;
                f[min_idx] = pages[i];
                t[min_idx] = time;
            }
            page_faults++;
        }
        printf("After %d: ", pages[i]);
        for (j = 0; j < frames; j++) printf("%d ", f[j]);
        printf("\n");
    }
    printf("LRU Page Faults = %d\n", page_faults);
    return 0;
}

