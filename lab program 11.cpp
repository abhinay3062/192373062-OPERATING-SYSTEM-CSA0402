#include <windows.h>
#include <stdio.h>


DWORD WINAPI thread_func(LPVOID arg) {
    const char *name = (const char*)arg;

    for (int i = 1; i <= 5; ++i) {
        printf("%s: iteration %d\n", name, i);
        fflush(stdout);
        Sleep(200); 
    }

    return 0;
}

int main(void) {
    HANDLE t1, t2, t3;
    DWORD id1, id2, id3;

    t1 = CreateThread(NULL, 0, thread_func, (LPVOID)"Thread-A", 0, &id1);
    if (t1 == NULL) {
        perror("CreateThread t1 failed");
        return 1;
    }

    t2 = CreateThread(NULL, 0, thread_func, (LPVOID)"Thread-B", 0, &id2);
    if (t2 == NULL) {
        perror("CreateThread t2 failed");
        CloseHandle(t1);
        return 1;
    }

    t3 = CreateThread(NULL, 0, thread_func, (LPVOID)"Thread-C", 0, &id3);
    if (t3 == NULL) {
        perror("CreateThread t3 failed");
        CloseHandle(t1);
        CloseHandle(t2);
        return 1;
    }

    HANDLE arr[3] = { t1, t2, t3 };
    WaitForMultipleObjects(3, arr, TRUE, INFINITE);

    CloseHandle(t1);
    CloseHandle(t2);
    CloseHandle(t3);

    printf("All threads finished.\n");
    return 0;
}

