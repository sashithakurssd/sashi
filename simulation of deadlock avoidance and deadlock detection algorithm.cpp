#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>

#define PROCESSES 5
#define RESOURCES 3  // fixed typo from "Resources" to "RESOURCES"

bool allocateResources(int process, int request[], int available[], int allocation[PROCESSES][RESOURCES])
{
    for(int i = 0; i < RESOURCES; i++) {
        if(request[i] > available[i]) { // fixed "requst" typo
            printf("Request Denied: Not enough resources available.\n");
            return false;
        }
    }
    for(int i = 0; i < RESOURCES; i++) {
        available[i] -= request[i];
        allocation[process][i] += request[i]; // fixed syntax error here
    }
    printf("Request Granted.\n");
    return true;
}

int main() {
	printf("\t\t*Simulation of deadlock avoidance and deadlock detection algorithm*\n");
    int available[RESOURCES] = {10, 5, 7};
    int allocation[PROCESSES][RESOURCES] = {0};

    int request1[RESOURCES] = {3, 2, 2};
    int request2[RESOURCES] = {1, 0, 3};

    allocateResources(1, request1, available, allocation); // fixed function name and parameter issues
    allocateResources(2, request2, available, allocation);

    printf("Current Resource Allocation:\n");
    for(int i = 0; i < PROCESSES; i++) {
        printf("Process %d: ", i);
        for(int j = 0; j < RESOURCES; j++) {
            printf("%d ", allocation[i][j]);
        }
        printf("\n");
    }
    printf(" saugat dahal ");

    return 0;
}
