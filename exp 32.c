#include <stdio.h>

int main() {
    int pages[20], frame[10], time[10];
    int n, f, count = 0, faults = 0, i, j, pos, min;

    printf("Enter number of pages: ");
    scanf("%d", &n);
    printf("Enter page numbers: ");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);
    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++) {
        frame[i] = -1;
        time[i] = 0;
    }

    for (i = 0; i < n; i++) {
        int flag = 0;
        for (j = 0; j < f; j++) {
            if (frame[j] == pages[i]) {
                count++;
                time[j] = count;
                flag = 1;
                break;
            }
        }
        if (!flag) {
            int empty = -1;
            for (j = 0; j < f; j++)
                if (frame[j] == -1) { empty = j; break; }

            if (empty != -1)
                pos = empty;
            else {
                min = time[0];
                pos = 0;
                for (j = 1; j < f; j++)
                    if (time[j] < min) { min = time[j]; pos = j; }
            }

            frame[pos] = pages[i];
            count++;
            time[pos] = count;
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

