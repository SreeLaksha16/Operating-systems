#include <stdio.h>

struct File {
    char name[10];
    int start, end;
};

int main() {
    int n, i, j, k, blocks[10][2];
    struct File files[10];

    printf("Enter number of files: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter file name: ");
        scanf("%s", files[i].name);
        printf("Enter number of blocks: ");
        int b;
        scanf("%d", &b);
        printf("Enter block chain: ");
        for (j = 0; j < b; j++)
            scanf("%d %d", &blocks[j][0], &blocks[j][1]);
        files[i].start = blocks[0][0];
        files[i].end = blocks[b - 1][0];
    }

    printf("\nFile\tStart\tEnd\n");
    for (i = 0; i < n; i++)
        printf("%s\t%d\t%d\n", files[i].name, files[i].start, files[i].end);

    return 0;
}

