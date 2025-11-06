/* file: memory_fit.c
   First, Best, Worst fit simulation. ANSI-safe.
*/
#include <stdio.h>

#define BLOCKS 5
#define PROCESSES 4

void print_result(int alloc[]) {
    int i;
    for (i = 0; i < PROCESSES; i++) {
        if (alloc[i] != -1) printf("Process %d -> Block %d\n", i+1, alloc[i]+1);
        else printf("Process %d -> Not Allocated\n", i+1);
    }
}

void simulate(int strategy) {
    int blocks[BLOCKS] = {100, 500, 200, 300, 600};
    int pro[PROCESSES] = {212, 417, 112, 426};
    int alloc[PROCESSES];
    int i, j, idx;

    for (i = 0; i < PROCESSES; i++) alloc[i] = -1;

    for (i = 0; i < PROCESSES; i++) {
        idx = -1;
        for (j = 0; j < BLOCKS; j++) {
            if (blocks[j] >= pro[i]) {
                if (strategy == 0) { idx = j; break; }           /* first */
                if (strategy == 1) { /* best */ 
                    if (idx == -1 || blocks[j] < blocks[idx]) idx = j;
                }
                if (strategy == 2) { /* worst */
                    if (idx == -1 || blocks[j] > blocks[idx]) idx = j;
                }
            }
        }
        if (idx != -1) { alloc[i] = idx; blocks[idx] -= pro[i]; }
    }
    print_result(alloc);
}

int main() {
    printf("First Fit:\n"); simulate(0);
    printf("\nBest Fit:\n"); simulate(1);
    printf("\nWorst Fit:\n"); simulate(2);
    return 0;
}

