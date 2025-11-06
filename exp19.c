/* file: mutex_producer_consumer.c
   Dev-C++ (MinGW) friendly. Uses pthread mutex (no special command line).
*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#ifdef _WIN32
#include <windows.h>
#define sleep(x) Sleep(1000*(x))
#else
#include <unistd.h>
#endif

#define BUFSIZE 5
int buffer[BUFSIZE];
int in = 0, out = 0, count = 0;
pthread_mutex_t mutex;
pthread_cond_t not_empty, not_full;

void *producer(void *arg) {
    int i;
    for (i = 1; i <= 10; i++) {
        pthread_mutex_lock(&mutex);
        while (count == BUFSIZE) pthread_cond_wait(&not_full, &mutex);
        buffer[in] = i;
        in = (in + 1) % BUFSIZE;
        count++;
        printf("Produced %d (count=%d)\n", i, count);
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

void *consumer(void *arg) {
    int i, item;
    for (i = 1; i <= 10; i++) {
        pthread_mutex_lock(&mutex);
        while (count == 0) pthread_cond_wait(&not_empty, &mutex);
        item = buffer[out];
        out = (out + 1) % BUFSIZE;
        count--;
        printf("Consumed %d (count=%d)\n", item, count);
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main() {
    pthread_t p, c;
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);

    pthread_join(p, NULL);
    pthread_join(c, NULL);

    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);
    pthread_mutex_destroy(&mutex);
    return 0;
}

