/* file: reader_writer.c
   Simple readers-writers with semaphores (writer preference).
*/
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#ifdef _WIN32
#include <windows.h>
#define sleep(x) Sleep(1000*(x))
#else
#include <unistd.h>
#endif

sem_t mutex;    // for readcount
sem_t wrt;      // for writers
int readcount = 0;
int data = 0;

void *reader(void *arg) {
    int id = *(int*)arg;
    sem_wait(&mutex);
    readcount++;
    if (readcount == 1) sem_wait(&wrt);
    sem_post(&mutex);

    printf("Reader %d: read data = %d\n", id, data);
    sleep(1);

    sem_wait(&mutex);
    readcount--;
    if (readcount == 0) sem_post(&wrt);
    sem_post(&mutex);
    return NULL;
}

void *writer(void *arg) {
    int id = *(int*)arg;
    sem_wait(&wrt);
    data += 10;
    printf("Writer %d: wrote data = %d\n", id, data);
    sleep(1);
    sem_post(&wrt);
    return NULL;
}

int main() {
    pthread_t r1, r2, w1, w2;
    int a=1,b=2,c=1,d=2;
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);

    pthread_create(&r1, NULL, reader, &a);
    pthread_create(&w1, NULL, writer, &c);
    pthread_create(&r2, NULL, reader, &b);
    pthread_create(&w2, NULL, writer, &d);

    pthread_join(r1, NULL);
    pthread_join(r2, NULL);
    pthread_join(w1, NULL);
    pthread_join(w2, NULL);

    sem_destroy(&mutex);
    sem_destroy(&wrt);
    return 0;
}

