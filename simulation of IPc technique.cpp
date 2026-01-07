#include <windows.h>
#include <stdio.h>
#include <string.h>

int main() {
	printf("\t\t*simulation of IPC technique*\n");
    const char *shared_mem_name = "SharedMemoryExample";
    const char *message = "Hello from parent process";

    HANDLE hMapFile;
    LPVOID pBuf;

    // Create a file mapping object (shared memory)
    hMapFile = CreateFileMapping(
        INVALID_HANDLE_VALUE,   // Use paging file
        NULL,                   // Default security
        PAGE_READWRITE,         // Read/write access
        0,                      // Maximum object size (high-order DWORD)
        256,                    // Maximum object size (low-order DWORD)
        shared_mem_name         // Name of mapping object
    );

    if (hMapFile == NULL) {
        printf("Could not create file mapping object (%d).\n", GetLastError());
        return 1;
    }

    // Map shared memory to process space
    pBuf = MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 256);
    if (pBuf == NULL) {
        printf("Could not map view of file (%d).\n", GetLastError());
        CloseHandle(hMapFile);
        return 1;
    }

    // Copy message (Parent process writes)
    CopyMemory(pBuf, message, strlen(message) + 1);
    printf("Parent wrote to shared memory: %s\n", (char *)pBuf);

    // Now simulate child process reading the shared memory
    printf("Child read from shared memory: %s\n", (char *)pBuf);

    // Clean up
    UnmapViewOfFile(pBuf);
    CloseHandle(hMapFile);
    printf("saugat dahal");

    return 0;
}

