#include <stdio.h>

#define TOTAL_BLOCKS 32   // Total blocks in disk

// Function to display bit vector
void displayBitVector(int bitVector[]) {
    for (int i = 0; i < TOTAL_BLOCKS; i++) {
        printf("%d ", bitVector[i]);
    }
    printf("\n");
}

int main() {
    printf("\t\t* Free Space Management using Bit Vector *\n");

    int bitVector[TOTAL_BLOCKS] = {0}; // Initialize all blocks as free (0)

    // Allocating some blocks (set 1 = allocated)
    bitVector[3] = 1;
    bitVector[7] = 1;
    bitVector[12] = 1;

    printf("Bit Vector Representation:\n");
    displayBitVector(bitVector);

    printf("\nSaugat dahal\n");
    return 0;
}

