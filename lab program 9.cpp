#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

int main() {
    HANDLE hMapFile;
    LPCTSTR pBuf;

    
    hMapFile = CreateFileMapping(
        INVALID_HANDLE_VALUE,   
        NULL,                  
        PAGE_READWRITE,         
        0,                     
        1024,                 
        TEXT("MySharedMemory") 
    );

    if (hMapFile == NULL) {
        printf("Could not create file mapping object (%lu).\n", GetLastError());
        return 1;
    }

    pBuf = (LPTSTR) MapViewOfFile(
        hMapFile,               
        FILE_MAP_ALL_ACCESS,    
        0,
        0,
        1024
    );

    if (pBuf == NULL) {
        printf("Could not map view of file (%lu).\n", GetLastError());
        CloseHandle(hMapFile);
        return 1;
    }

    printf("Parent: Enter message to write: ");
    fgets((char*)pBuf, 1024, stdin);
    printf("Parent: Written to shared memory: %s", (char*)pBuf);

    printf("\nChild: Reading from shared memory...\n");
    printf("Child: Message read: %s\n", (char*)pBuf);

    UnmapViewOfFile(pBuf);
    CloseHandle(hMapFile);

    return 0;
}

