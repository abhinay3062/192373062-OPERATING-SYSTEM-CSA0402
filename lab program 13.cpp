#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

void* task1(void* arg) {
    for (int i = 1; i <= 5; i++) {
        printf("Task 1 (Thread 1) - iteration %d\n", i);
        sleep(1); 
    }
    pthread_exit(NULL);
}

void* task2(void* arg) {
    for (int i = 1; i <= 5; i++) {
        printf("Task 2 (Thread 2) - iteration %d\n", i);
        sleep(1);
    }
    pthread_exit(NULL);
}

void* task3(void* arg) {
    for (int i = 1; i <= 5; i++) {
        printf("Task 3 (Thread 3) - iteration %d\n", i);
        sleep(1);
    }
    pthread_exit(NULL);
}

int main() {
    pthread_t t1, t2, t3;

    printf("Main: Creating threads...\n");

    pthread_create(&t1, NULL, task1, NULL);
    pthread_create(&t2, NULL, task2, NULL);
    pthread_create(&t3, NULL, task3, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("Main: All threads finished. Exiting program.\n");
    return 0;
}

