#include <windows.h>
#include <stdio.h>

int readcount = 0;
HANDLE mutexRC;   
HANDLE db;       

DWORD WINAPI reader(LPVOID id) {
    int r = (int)(intptr_t)id;

    WaitForSingleObject(mutexRC, INFINITE);
    readcount++;
    if (readcount == 1)
        WaitForSingleObject(db, INFINITE);
    ReleaseMutex(mutexRC);

    printf("Reader %d is reading\n", r);
    Sleep(300); 
    printf("Reader %d finished reading\n", r);

    WaitForSingleObject(mutexRC, INFINITE);
    readcount--;
    if (readcount == 0)
        ReleaseSemaphore(db, 1, NULL);
    ReleaseMutex(mutexRC);

    return 0;
}


DWORD WINAPI writer(LPVOID id) {
    int w = (int)(intptr_t)id;

    WaitForSingleObject(db, INFINITE);
    printf("Writer %d is writing\n", w);
    Sleep(500); 
    printf("Writer %d finished writing\n", w);
    ReleaseSemaphore(db, 1, NULL);

    return 0;
}


int main() {
    HANDLE readers[3], writers[2];
    DWORD tid;

    mutexRC = CreateMutex(NULL, FALSE, NULL);
    db = CreateSemaphore(NULL, 1, 1, NULL);

    for (int i = 0; i < 3; i++)
        readers[i] = CreateThread(NULL, 0, reader, (LPVOID)(intptr_t)(i + 1), 0, &tid);

    for (int i = 0; i < 2; i++)
        writers[i] = CreateThread(NULL, 0, writer, (LPVOID)(intptr_t)(i + 1), 0, &tid);

    HANDLE allThreads[5];
    for (int i = 0; i < 3; i++) allThreads[i] = readers[i];
    for (int i = 0; i < 2; i++) allThreads[i + 3] = writers[i];

    WaitForMultipleObjects(5, allThreads, TRUE, INFINITE);

    CloseHandle(mutexRC);
    CloseHandle(db);

    printf("\nAll readers and writers have finished.\n");
    return 0;
}

