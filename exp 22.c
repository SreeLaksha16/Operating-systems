/* file: posix_file_calls.c
   Demonstrates open, read, write, lseek, stat, opendir/readdir (POSIX).
   On Windows Dev-C++ you may need POSIX environment (Cygwin/MinGW with dirent).
*/
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

int main() {
    int fd;
    char buf[256];
    ssize_t n;
    struct stat st;

    fd = open("example.txt", O_CREAT | O_RDWR, 0644);
    if (fd < 0) { perror("open"); return 1; }

    write(fd, "Hello POSIX\n", 12);
    lseek(fd, 0, SEEK_SET);
    n = read(fd, buf, sizeof(buf)-1);
    if (n > 0) {
        buf[n] = '\0';
        printf("Read: %s", buf);
    }
    fstat(fd, &st);
    printf("File size = %ld\n", (long)st.st_size);
    close(fd);

    printf("Directory listing for current directory:\n");
    DIR *d = opendir(".");
    if (d) {
        struct dirent *entry;
        while ((entry = readdir(d)) != NULL) {
            printf("  %s\n", entry->d_name);
        }
        closedir(d);
    }
    return 0;
}

