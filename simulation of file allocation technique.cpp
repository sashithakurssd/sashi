#include <stdio.h>
#include <stdbool.h>
#define DISK_SIZE 100

int disk[DISK_SIZE] = {0}; // 0 = free block, non-zero = allocated block

// Function to allocate contiguous blocks for a file
bool allocate_contiguous(int file_id, int file_size) {
    int start = -1;

    for (int i = 0; i <= DISK_SIZE - file_size; i++) {
        bool can_allocate = true;

        for (int j = 0; j < file_size; j++) {
            if (disk[i + j] != 0) {
                can_allocate = false;
                break;
            }
        }

        if (can_allocate) {
            start = i;
            break;
        }
    }

    if (start == -1) {
        printf("Cannot allocate file %d. Not enough contiguous space.\n", file_id);
        return false;
    }

    for (int i = start; i < start + file_size; i++) {
        disk[i] = file_id;
    }

    printf("File %d allocated from block %d to %d.\n", file_id, start, start + file_size - 1);
    return true;
}

// Function to deallocate blocks of a file
void deallocate_contiguous(int file_id) {
    for (int i = 0; i < DISK_SIZE; i++) {
        if (disk[i] == file_id) {
            disk[i] = 0;
        }
    }
    printf("File %d deallocated.\n", file_id);
}

// Function to display the disk status
void display_disk() {
    for (int i = 0; i < DISK_SIZE; i++) {
        printf("%d ", disk[i]);
    }
    printf("\n");
}

int main() {
	printf("\t\t*simulation of file Allocation technique*\n");
    allocate_contiguous(1, 10);   // Allocating file 1 of size 10
    allocate_contiguous(2, 20);   // Allocating file 2 of size 20
    display_disk();

    deallocate_contiguous(1);     // Deallocating file 1
    display_disk();

    allocate_contiguous(3, 5);    // Allocating file 3 of size 5
    display_disk();
    printf("saugat dahal");

    return 0;
}

