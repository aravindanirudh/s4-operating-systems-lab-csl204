#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/shm.h>
#include <string.h>
#include <semaphore.h>
#include <pthread.h>

#define BUFFERSIZE 5

sem_t empty;
sem_t full;
int in = 0, out = 0;
int buffer[BUFFERSIZE];
pthread_mutex_t m1;

void *producer() {
    int item;
    for (int i = 0; i < BUFFERSIZE; i++) {
        item = rand();
        sem_wait(&empty);
        pthread_mutex_lock(&m1);

        buffer[in] = item;
        printf("Producer inserted item %d at position %d\n", item, in);
        in = (in + 1) % BUFFERSIZE;

        pthread_mutex_unlock(&m1);
        sem_post(&full);
    }
    return NULL;
}

void *consumer() {
    int item;
    for (int i = 0; i < BUFFERSIZE; i++) {
        sem_wait(&full);
        pthread_mutex_lock(&m1);

        item = buffer[out];
        printf("Consumer consumed item %d from position %d\n", item, out);
        out = (out + 1) % BUFFERSIZE;

        pthread_mutex_unlock(&m1);
        sem_post(&empty);
    }
    return NULL;
}

int main() {
    pthread_t pro, con;

    pthread_mutex_init(&m1, NULL);

    sem_init(&empty, 0, BUFFERSIZE);
    sem_init(&full, 0, 0);

    pthread_create(&pro, NULL, producer, NULL);
    pthread_create(&con, NULL, consumer, NULL);

    pthread_join(pro, NULL);
    pthread_join(con, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    pthread_mutex_destroy(&m1);
    return 0;
}

