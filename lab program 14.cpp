#include <windows.h>
#include <stdio.h>

#define N 2   

HANDLE chopstick[N];   
DWORD WINAPI philosopher(LPVOID num) {
    int id;
    int iter;

    id = (int)(LONG_PTR)num;

    for (iter = 0; iter < 3; iter++) {   
        printf("Philosopher %d is thinking\n", id + 1);
        Sleep(500);

        if (id != N - 1) {
            WaitForSingleObject(chopstick[(id + 1) % N], INFINITE);
            WaitForSingleObject(chopstick[id], INFINITE);
        } else {
            WaitForSingleObject(chopstick[id], INFINITE);
            WaitForSingleObject(chopstick[(id + 1) % N], INFINITE);
        }

        printf("Philosopher %d is eating\n", id + 1);
        Sleep(500);

        ReleaseSemaphore(chopstick[id], 1, NULL);
        ReleaseSemaphore(chopstick[(id + 1) % N], 1, NULL);

        printf("Philosopher %d finished eating\n", id + 1);
        Sleep(500);
    }

    return 0;
}

int main() {
    HANDLE threads[N];
    DWORD threadId[N];
    int i;

    for (i = 0; i < N; i++) {
        chopstick[i] = CreateSemaphore(NULL, 1, 1, NULL);
    }

    for (i = 0; i < N; i++) {
        threads[i] = CreateThread(NULL, 0, philosopher, (LPVOID)(LONG_PTR)i, 0, &threadId[i]);
    }

    WaitForMultipleObjects(N, threads, TRUE, INFINITE);

    for (i = 0; i < N; i++) {
        CloseHandle(chopstick[i]);
        CloseHandle(threads[i]);
    }

    printf("All philosophers have finished dining.\n");
    return 0;
}

