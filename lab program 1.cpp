#include <stdio.h>
#include <windows.h>

int main() {
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    printf("--- Parent Process ---\n");
    printf("Parent PID: %lu\n", GetCurrentProcessId());

    if (CreateProcess(
        NULL,                
        "notepad.exe",       
        NULL, NULL, FALSE, 0,
        NULL, NULL, &si, &pi)
    ) {
        printf("Child Process created successfully!\n");
        printf("Child PID: %lu\n", pi.dwProcessId);
    } else {
        printf("Error: Unable to create child process.\n");
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}

