#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <windows.h>   // for Sleep()

#define NUM_PHILOSOPHERS 5
#define EAT_COUNT 3     // Number of times each philosopher eats

sem_t mutex;
sem_t forks[NUM_PHILOSOPHERS];

void* philosopher(void* num)
{
    int phil = *(int*)num;
    int eatTimes = 0;

    while (eatTimes < EAT_COUNT)
    {
        printf("Philosopher %d is thinking.\n", phil);
        Sleep(1000); // Thinking time

        // Try to pick up forks
        sem_wait(&mutex);
        sem_wait(&forks[phil]);
        sem_wait(&forks[(phil + 1) % NUM_PHILOSOPHERS]);
        sem_post(&mutex);

        printf("Philosopher %d is eating. (Time %d)\n", phil, eatTimes + 1);
        Sleep(2000); // Eating time

        // Put down forks
        sem_post(&forks[phil]);
        sem_post(&forks[(phil + 1) % NUM_PHILOSOPHERS]);

        eatTimes++;
    }

    printf("Philosopher %d has finished eating.\n", phil);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_PHILOSOPHERS];
    int philosopher_numbers[NUM_PHILOSOPHERS];
    int i;

    sem_init(&mutex, 0, 1);

    for (i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        sem_init(&forks[i], 0, 1);
    }

    // Create threads
    for (i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        philosopher_numbers[i] = i;
        pthread_create(&threads[i], NULL, philosopher, &philosopher_numbers[i]);
    }

    // Join threads
    for (i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    // Cleanup
    for (i = 0; i < NUM_PHILOSOPHERS; i++)
    {
        sem_destroy(&forks[i]);
    }
    sem_destroy(&mutex);

    printf("\nAll philosophers have finished eating.\n");
    return 0;
}

