#include <stdio.h>
#include <stdlib.h>

int main() {
    int n, i, head, seek = 0;
    int queue[20];

    printf("Enter number of requests: ");
    scanf("%d", &n);
    printf("Enter request sequence: ");
    for (i = 0; i < n; i++)
        scanf("%d", &queue[i]);
    printf("Enter initial head position: ");
    scanf("%d", &head);

    for (i = 0; i < n; i++) {
        seek += abs(queue[i] - head);
        head = queue[i];
    }

    printf("Total Seek Time: %d\n", seek);
    printf("Average Seek Time: %.2f\n", (float)seek / n);
    return 0;
}

