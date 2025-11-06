#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, j, head, seek = 0;
    int queue[20], disk_size;

    printf("Enter disk size: ");
    scanf("%d", &disk_size);
    printf("Enter number of requests: ");
    scanf("%d", &n);
    printf("Enter request sequence: ");
    for (i = 0; i < n; i++)
        scanf("%d", &queue[i]);
    printf("Enter initial head position: ");
    scanf("%d", &head);

    // Sort the request sequence
    for (i = 0; i < n - 1; i++)
        for (j = i + 1; j < n; j++)  // j declared above
            if (queue[i] > queue[j]) {
                int t = queue[i];
                queue[i] = queue[j];
                queue[j] = t;
            }

    int pos = 0;
    for (i = 0; i < n; i++)
        if (head < queue[i]) {
            pos = i;
            break;
        }

    for (i = pos; i < n; i++) {
        seek += abs(queue[i] - head);
        head = queue[i];
    }

    seek += abs((disk_size - 1) - head);
    head = 0;
    seek += disk_size - 1;

    for (i = 0; i < pos; i++) {
        seek += abs(queue[i] - head);
        head = queue[i];
    }

    printf("Total Seek Time: %d\n", seek);
    return 0;
}

