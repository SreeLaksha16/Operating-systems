/* file: disk_scheduling.c
   FCFS, SCAN, C-SCAN examples.
*/
#include <stdio.h>
#include <stdlib.h>

int absv(int x) { return x < 0 ? -x : x; }

int fcfs(int req[], int n, int head) {
    int i, seek = 0;
    for (i = 0; i < n; i++) {
        seek += absv(head - req[i]);
        head = req[i];
    }
    return seek;
}

/* simplified SCAN for demonstration (assume head moves toward 0 first) */
int scan(int req[], int n, int head, int disk_size) {
    int i, j, seek = 0, left[50], right[50], l=0, r=0;
    for (i = 0; i < n; i++) {
        if (req[i] < head) left[l++] = req[i];
        else right[r++] = req[i];
    }
    /* sort left descending, right ascending: simple bubble sort */
    for (i = 0; i < l-1; i++) for (j = 0; j < l-1-i; j++) if (left[j] < left[j+1]) { int t = left[j]; left[j]=left[j+1]; left[j+1]=t; }
    for (i = 0; i < r-1; i++) for (j = 0; j < r-1-i; j++) if (right[j] > right[j+1]) { int t = right[j]; right[j]=right[j+1]; right[j+1]=t; }

    int cur = head;
    for (i = 0; i < l; i++) { seek += absv(cur - left[i]); cur = left[i]; }
    seek += absv(cur - 0); cur = 0;
    for (i = 0; i < r; i++) { seek += absv(cur - right[i]); cur = right[i]; }
    return seek;
}

/* simplified C-SCAN: moves in one direction and jumps to other end */
int cscan(int req[], int n, int head, int disk_size) {
    int i, j, seek = 0, left[50], right[50], l=0, r=0;
    for (i = 0; i < n; i++) {
        if (req[i] < head) left[l++] = req[i];
        else right[r++] = req[i];
    }
    /* sort left ascending, right ascending */
    for (i = 0; i < l-1; i++) for (j = 0; j < l-1-i; j++) if (left[j] > left[j+1]) { int t = left[j]; left[j]=left[j+1]; left[j+1]=t; }
    for (i = 0; i < r-1; i++) for (j = 0; j < r-1-i; j++) if (right[j] > right[j+1]) { int t = right[j]; right[j]=right[j+1]; right[j+1]=t; }

    int cur = head;
    for (i = 0; i < r; i++) { seek += absv(cur - right[i]); cur = right[i]; }
    seek += absv(cur - (disk_size-1)); /* to end */
    cur = 0; /* wrap to beginning */
    for (i = 0; i < l; i++) { seek += absv(cur - left[i]); cur = left[i]; }
    return seek;
}

int main() {
    int requests[] = {82,170,43,140,24,16,190};
    int n = sizeof(requests)/sizeof(requests[0]);
    int head = 50;
    int disk_size = 200;
    printf("FCFS seek = %d\n", fcfs(requests, n, head));
    printf("SCAN seek = %d\n", scan(requests, n, head, disk_size));
    printf("C-SCAN seek = %d\n", cscan(requests, n, head, disk_size));
    return 0;
}

