/* file: page_optimal.c */
#include <stdio.h>

int find_opt_index(int f[], int frames, int pages[], int n, int cur) {
    int i, j, far = -1, idx = -1;
    for (i = 0; i < frames; i++) {
        int found = 0;
        for (j = cur+1; j < n; j++) if (f[i] == pages[j]) { found = 1; if (j > far) { far = j; idx = i; } break; }
        if (!found) return i;
    }
    if (idx == -1) return 0;
    return idx;
}

int main() {
    int pages[] = {7,0,1,2,0,3,0,4,2,3,0,3,2};
    int n = sizeof(pages)/sizeof(pages[0]);
    int frames = 3;
    int f[10], i, j, page_faults = 0;

    for (i = 0; i < frames; i++) f[i] = -1;

    for (i = 0; i < n; i++) {
        int found = 0;
        for (j = 0; j < frames; j++) if (f[j] == pages[i]) { found = 1; break; }
        if (!found) {
            int replace = find_opt_index(f, frames, pages, n, i);
            f[replace] = pages[i];
            page_faults++;
        }
        printf("After %d: ", pages[i]);
        for (j = 0; j < frames; j++) printf("%d ", f[j]);
        printf("\n");
    }
    printf("Optimal Page Faults = %d\n", page_faults);
    return 0;
}

