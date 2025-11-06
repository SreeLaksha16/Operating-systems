/* file: thread_basic.c */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

void *func(void *arg) {
    int id = *(int*)arg;
    printf("Thread %d started\n", id);
    pthread_exit((void*) (size_t)(id*10));
    return NULL;
}

int main() {
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;
    void *ret1, *ret2;

    pthread_create(&t1, NULL, func, &id1);
    pthread_create(&t2, NULL, func, &id2);

    pthread_join(t1, &ret1);
    pthread_join(t2, &ret2);

    printf("Return from t1 = %d\n", (int)(size_t)ret1);
    printf("Return from t2 = %d\n", (int)(size_t)ret2);
    printf("t1 == t2? %s\n", pthread_equal(t1, t2) ? "Yes" : "No");
    return 0;
}

