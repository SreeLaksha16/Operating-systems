#include <stdio.h>

int main() {
    int n, i, j, index[10], blocks[10][10], count[10];
    char name[10][10];

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter file name: ");
        scanf("%s", name[i]);
        printf("Enter index block number: ");
        scanf("%d", &index[i]);
        printf("Enter number of blocks: ");
        scanf("%d", &count[i]);
        printf("Enter blocks: ");
        for (j = 0; j < count[i]; j++)
            scanf("%d", &blocks[i][j]);
    }

    printf("\nFile\tIndex\tBlocks\n");
    for (i = 0; i < n; i++) {
        printf("%s\t%d\t", name[i], index[i]);
        for (j = 0; j < count[i]; j++)
            printf("%d ", blocks[i][j]);
        printf("\n");
    }
    return 0;
}

