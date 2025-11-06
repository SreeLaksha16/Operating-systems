#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>

int main() {
    struct _stat info;
    char filename[50];

    printf("Enter filename: ");
    scanf("%s", filename);

    if (_stat(filename, &info) == 0) {
        printf("\nFile Permissions for %s:\n", filename);
        printf("User:  Read(%c) Write(%c) Execute(%c)\n",
               (info.st_mode & _S_IREAD) ? 'Y' : 'N',
               (info.st_mode & _S_IWRITE) ? 'Y' : 'N',
               (info.st_mode & _S_IEXEC) ? 'Y' : 'N');
    } else {
        printf("File not found.\n");
    }
    return 0;
}

