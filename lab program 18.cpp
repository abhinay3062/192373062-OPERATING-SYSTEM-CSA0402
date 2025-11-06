#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define SIZE 5

int buffer[SIZE], in = 0, out = 0;
sem_t empty, full, mutex;

void *producer(void *arg) {
    int item, i;
    for (i = 0; i < 10; i++) {
        item = rand() % 100;          
        sem_wait(&empty);             
        sem_wait(&mutex);             

        buffer[in] = item;
        printf("Producer produced %d\n", item);
        in = (in + 1) % SIZE;

        sem_post(&mutex);            
        sem_post(&full);              
    }
    return NULL;
}

void *consumer(void *arg) {
    int item, i;
    for (i = 0; i < 10; i++) {
        sem_wait(&full);             
        sem_wait(&mutex);             

        item = buffer[out];
        printf("Consumer consumed %d\n", item);
        out = (out + 1) % SIZE;

        sem_post(&mutex);             
        sem_post(&empty);            
    }
    return NULL;
}

int main() {
    pthread_t prodThread, consThread;

    sem_init(&empty, 0, SIZE);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);

    pthread_create(&prodThread, NULL, producer, NULL);
    pthread_create(&consThread, NULL, consumer, NULL);

    pthread_join(prodThread, NULL);
    pthread_join(consThread, NULL);

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    printf("All threads finished. Buffer operations complete.\n");
    return 0;
}

