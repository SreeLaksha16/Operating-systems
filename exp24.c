/* file: my_grep.c */
#include <stdio.h>
#include <string.h>

int main() {
    FILE *fp = fopen("input.txt", "r");
    char line[512];
    const char *pattern = "needle"; /* change as needed */

    if (!fp) { perror("fopen"); return 1; }
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, pattern)) printf("%s", line);
    }
    fclose(fp);
    return 0;
}

