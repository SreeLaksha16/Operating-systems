#include <stdio.h>

int main() {
    int n, tq, time = 0, remain, i;
    printf("Enter number of processes and Time Quantum: ");
    scanf("%d%d", &n, &tq);

    int at[20], bt[20], rt[20], ct[20], wt[20], tat[20];

    for (i = 0; i < n; i++) {
        printf("P%d AT BT: ", i + 1);
        scanf("%d%d", &at[i], &bt[i]);
        rt[i] = bt[i];
    }

    remain = n;
    while (remain > 0) {
        int done = 1;
        for (i = 0; i < n; i++) {
            if (rt[i] > 0 && at[i] <= time) {
                done = 0;
                if (rt[i] > tq) {
                    time += tq;
                    rt[i] -= tq;
                } else {
                    time += rt[i];
                    ct[i] = time;
                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];
                    rt[i] = 0;
                    remain--;
                }
            }
        }
        if (done)
            time++;
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");
    float totalWT = 0, totalTAT = 0;
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               i + 1, at[i], bt[i], ct[i], tat[i], wt[i]);
        totalWT += wt[i];
        totalTAT += tat[i];
    }

    printf("\nAverage Waiting Time = %.2f\n", totalWT / n);
    printf("Average Turnaround Time = %.2f\n", totalTAT / n);

    return 0;
}

