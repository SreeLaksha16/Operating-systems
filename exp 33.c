#include <stdio.h>

int main() {
    int pages[20], frame[10];
    int n, f, i, j, k, pos, faults = 0, flag1, flag2, max, future[10];

    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter page numbers: ");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++)
        frame[i] = -1;

    for (i = 0; i < n; i++) {
        flag1 = flag2 = 0;
        for (j = 0; j < f; j++) {
            if (frame[j] == pages[i]) {
                flag1 = flag2 = 1;
                break;
            }
        }
        if (flag1 == 0) {
            for (j = 0; j < f; j++) {
                if (frame[j] == -1) {
                    frame[j] = pages[i];
                    faults++;
                    flag2 = 1;
                    break;
                }
            }
        }
        if (flag2 == 0) {
            for (j = 0; j < f; j++) {
                future[j] = -1;
                for (k = i + 1; k < n; k++) {
                    if (frame[j] == pages[k]) {
                        future[j] = k;
                        break;
                    }
                }
            }
            max = -1;
            for (j = 0; j < f; j++) {
                if (future[j] == -1) { pos = j; break; }
                if (future[j] > max) { max = future[j]; pos = j; }
            }
            frame[pos] = pages[i];
            faults++;
        }

        printf("\nFrames: ");
        for (j = 0; j < f; j++)
            if (frame[j] != -1)
                printf("%d ", frame[j]);
    }

    printf("\nTotal Page Faults: %d\n", faults);
    return 0;
}

