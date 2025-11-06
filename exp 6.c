#include <stdio.h>

struct Process {
    int pid;        // Process ID
    int bt;         // Burst Time
    int pr;         // Priority (smaller number = higher priority)
    int rt;         // Remaining Time
    int wt;         // Waiting Time
    int tat;        // Turnaround Time
    int completed;  // Completion flag
};

int main() {
    int n, i, time = 0, completed = 0, min_pr;
    float total_wt = 0, total_tat = 0;
    struct Process p[10];
    int current = -1;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Burst Time and Priority for Process %d: ", i + 1);
        scanf("%d %d", &p[i].bt, &p[i].pr);
        p[i].rt = p[i].bt;
        p[i].completed = 0;
        p[i].wt = 0;
        p[i].tat = 0;
    }

    printf("\nGantt Chart (Process Execution Order):\n");

    while (completed != n) {
        min_pr = 9999;
        current = -1;

        for (i = 0; i < n; i++) {
            if (p[i].rt > 0 && p[i].pr < min_pr) {
                min_pr = p[i].pr;
                current = i;
            }
        }

        if (current == -1)
            break;

        printf("P%d ", p[current].pid);

        p[current].rt--;
        time++;

        if (p[current].rt == 0) {
            p[current].completed = 1;
            completed++;
            p[current].tat = time;
            p[current].wt = p[current].tat - p[current].bt;
            total_wt += p[current].wt;
            total_tat += p[current].tat;
        }
    }

    printf("\n\nProcess\tBT\tPriority\tWT\tTAT\n");
    for (i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t\t%d\t%d\n", p[i].pid, p[i].bt, p[i].pr, p[i].wt, p[i].tat);

    printf("\nAverage Waiting Time = %.2f", total_wt / n);
    printf("\nAverage Turnaround Time = %.2f\n", total_tat / n);

    return 0;
}

