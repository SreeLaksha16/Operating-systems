#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, j, head, seek = 0, dir;
    int queue[20];
    int disk_size, pos;

    printf("Enter disk size: ");
    scanf("%d", &disk_size);

    printf("Enter number of requests: ");
    scanf("%d", &n);

    printf("Enter request sequence: ");
    for (i = 0; i < n; i++)
        scanf("%d", &queue[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter direction (0 for left, 1 for right): ");
    scanf("%d", &dir);

    // Sort the request queue
    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (queue[i] > queue[j]) {
                int t = queue[i];
                queue[i] = queue[j];
                queue[j] = t;
            }
        }
    }

    // Find position where head fits in the sorted queue
    pos = 0;
    for (i = 0; i < n; i++) {
        if (head < queue[i]) {
            pos = i;
            break;
        }
    }

    // If head is greater than all requests
    if (head > queue[n - 1])
        pos = n;

    // SCAN Disk Scheduling logic
    if (dir == 1) { // moving right
        for (i = pos; i < n; i++) {
            seek += abs(queue[i] - head);
            head = queue[i];
        }
        seek += abs((disk_size - 1) - head);
        head = disk_size - 1;
        for (i = pos - 1; i >= 0; i--) {
            seek += abs(queue[i] - head);
            head = queue[i];
        }
    } else { // moving left
        for (i = pos - 1; i >= 0; i--) {
            seek += abs(queue[i] - head);
            head = queue[i];
        }
        seek += head; // go to 0
        head = 0;
        for (i = pos; i < n; i++) {
            seek += abs(queue[i] - head);
            head = queue[i];
        }
    }

    printf("Total Seek Time: %d\n", seek);
    return 0;
}

