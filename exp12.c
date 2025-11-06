#include <stdio.h>

void allocate(char* name, int strategy) {
    int blocks[5] = {100, 500, 200, 300, 600};
    int pro[4] = {212, 417, 112, 426}, alloc[4] = {-1, -1, -1, -1};

    int i, j, idx;

    for (i = 0; i < 4; i++) {
        idx = -1;
        for (j = 0; j < 5; j++) {
            if (blocks[j] >= pro[i]) {
                if (strategy == 0) {  // First fit
                    idx = j;
                    break;
                }
                if (strategy == 1 && (idx == -1 || blocks[j] < blocks[idx]))  // Best fit
                    idx = j;
                if (strategy == 2 && (idx == -1 || blocks[j] > blocks[idx]))  // Worst fit
                    idx = j;
            }
        }
        if (idx != -1) {
            alloc[i] = idx;
            blocks[idx] -= pro[i];
        }
    }

    printf("\n%s Fit:\n", name);
    for (i = 0; i < 4; i++) {
        if (alloc[i] != -1)
            printf("Process %d -> Block %d\n", i + 1, alloc[i] + 1);
        else
            printf("Process %d -> Not Allocated\n", i + 1);
    }
}

int main() {
    allocate("First", 0);
    allocate("Best", 1);
    allocate("Worst", 2);
    return 0;
}

