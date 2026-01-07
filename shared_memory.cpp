#include <windows.h>
#include <stdio.h>
#include <string.h>

int main() {
    const char *shared_mem_name = "SharedMemoryExample";
    const char *message = "Hello from parent process";

    char buffer[100];
    HANDLE hMapFile;
    LPVOID pBuf;

    // Create a file mapping object
    hMapFile = CreateFileMapping(
        INVALID_HANDLE_VALUE,    // Use the paging file
        NULL,                    // Default security
        PAGE_READWRITE,          // Read/write access
        0,                       // Max object size (high-order DWORD)
        256,                     // Max object size (low-order DWORD)
        shared_mem_name          // Name of the mapping object
    );

    if (hMapFile == NULL) {
        fprintf(stderr, "Could not create file mapping object (%d).\n", GetLastError());
        return 1;
    }

    // Map the file into memory
    pBuf = MapViewOfFile(hMapFile, FILE_MAP_ALL_ACCESS, 0, 0, 256);
    if (pBuf == NULL) {
        fprintf(stderr, "Could not map view of file (%d).\n", GetLastError());
        CloseHandle(hMapFile);
        return 1;
    }

    CopyMemory(pBuf, message, strlen(message) + 1);
    printf("Parent wrote to shared memory: %s\n", (char *)pBuf);

    UnmapViewOfFile(pBuf);
    CloseHandle(hMapFile);

    return 0;
}

