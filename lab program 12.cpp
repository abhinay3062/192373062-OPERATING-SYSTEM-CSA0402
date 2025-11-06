#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <process.h>  

#define MAILSLOT_NAME "\\\\.\\mailslot\\MyMailslot"

void receiverThread(void *arg) {
    HANDLE hSlot;
    char buffer[100];
    DWORD bytesRead;

    
    hSlot = CreateMailslot(
        MAILSLOT_NAME,        
        0,                    
        MAILSLOT_WAIT_FOREVER,
        NULL                  
    );

    if (hSlot == INVALID_HANDLE_VALUE) {
        printf("Error creating mailslot. Code: %ld\n", GetLastError());
        _endthread();
        return;
    }

    printf("Receiver: Waiting for messages...\n");

    while (1) {
        if (ReadFile(hSlot, buffer, sizeof(buffer), &bytesRead, NULL)) {
            buffer[bytesRead] = '\0'; 
            printf("Receiver got: %s\n", buffer);

            if (strcmp(buffer, "exit") == 0) {
                printf("Receiver: Exiting...\n");
                break;
            }
        } else {
            printf("Error reading message. Code: %ld\n", GetLastError());
        }
    }

    CloseHandle(hSlot);
    _endthread();
}

void senderThread(void *arg) {
    HANDLE hFile;
    char message[100];
    DWORD bytesWritten;

    Sleep(1000); 

   
    hFile = CreateFile(
        MAILSLOT_NAME,        
        GENERIC_WRITE,        
        FILE_SHARE_READ,      
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hFile == INVALID_HANDLE_VALUE) {
        printf("Error connecting to mailslot. Code: %ld\n", GetLastError());
        _endthread();
        return;
    }

    printf("Sender: Type messages to send (type 'exit' to quit)\n");

    while (1) {
        printf("Message: ");
        fgets(message, sizeof(message), stdin);
        message[strcspn(message, "\n")] = 0;

        if (!WriteFile(hFile, message, strlen(message) + 1, &bytesWritten, NULL)) {
            printf("Error sending message. Code: %ld\n", GetLastError());
        } else {
            printf("Sender: Message sent!\n");
        }

        if (strcmp(message, "exit") == 0)
            break;
    }

    CloseHandle(hFile);
    _endthread();
}

int main() {
    printf("*** Message Passing Between Processes (Mailslot IPC Simulation) ***\n");

    
    _beginthread(receiverThread, 0, NULL);
    Sleep(500); 

   
    _beginthread(senderThread, 0, NULL);

    Sleep(15000);
    printf("\nMain: Communication ended.\n");

    return 0;
}

