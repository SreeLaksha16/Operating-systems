#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *src, *dest;
    char source[50], target[50];
    char ch;

    printf("Enter source file name: ");
    scanf("%s", source);
    printf("Enter target file name: ");
    scanf("%s", target);

    src = fopen(source, "r");
    if (src == NULL) {
        printf("Cannot open source file.\n");
        exit(1);
    }

    dest = fopen(target, "w");
    if (dest == NULL) {
        printf("Cannot open target file.\n");
        fclose(src);
        exit(1);
    }

    while ((ch = fgetc(src)) != EOF) {
        fputc(ch, dest);
    }

    printf("File copied successfully.\n");

    fclose(src);
    fclose(dest);
    return 0;
}

