#include <stdio.h>
#include <stdlib.h>

void FCFS(int requests[], int n, int head) {
    int seek = 0;
    printf("\nFCFS Order: %d", head);
    for (int i = 0; i < n; i++) {
        seek += abs(requests[i] - head);
        head = requests[i];
        printf(" -> %d", head);
    }
    printf("\nTotal Seek Time: %d\n", seek);
    printf("Average Seek Time: %.2f\n", (float)seek / n);
}

void SSTF(int requests[], int n, int head) {
    int seek = 0, completed[n], done = 0;
    for (int i = 0; i < n; i++) completed[i] = 0;

    printf("\nSSTF Order: %d", head);
    while (done < n) {
        int min = 1e9, idx = -1;
        for (int i = 0; i < n; i++) {
            if (!completed[i]) {
                int diff = abs(requests[i] - head);
                if (diff < min) {
                    min = diff;
                    idx = i;
                }
            }
        }
        completed[idx] = 1;
        seek += abs(requests[idx] - head);
        head = requests[idx];
        printf(" -> %d", head);
        done++;
    }
    printf("\nTotal Seek Time: %d\n", seek);
    printf("Average Seek Time: %.2f\n", (float)seek / n);
}

void SCAN(int requests[], int n, int head, int disk_size) {
    int seek = 0;
    int direction = 1; // 1 for right, -1 for left
    int done = 0;

    int *visited = (int*)calloc(n, sizeof(int));
    printf("\nSCAN Order: %d", head);

    while (done < n) {
        int next = -1, min = 1e9;
        for (int i = 0; i < n; i++) {
            if (!visited[i]) {
                int diff = requests[i] - head;
                if ((direction == 1 && diff >= 0 && diff < min) ||
                    (direction == -1 && diff <= 0 && -diff < min)) {
                    min = abs(diff);
                    next = i;
                }
            }
        }

        if (next == -1) {
            if (direction == 1) {
                seek += abs((disk_size - 1) - head);
                head = disk_size - 1;
            } else {
                seek += abs(head - 0);
                head = 0;
            }
            direction *= -1; // reverse
        } else {
            visited[next] = 1;
            seek += abs(requests[next] - head);
            head = requests[next];
            printf(" -> %d", head);
            done++;
        }
    }
    printf("\nTotal Seek Time: %d\n", seek);
    printf("Average Seek Time: %.2f\n", (float)seek / n);
    free(visited);
}

void CSCAN(int requests[], int n, int head, int disk_size) {
    int seek = 0, done = 0;
    int *visited = (int*)calloc(n, sizeof(int));
    printf("\nC-SCAN Order: %d", head);

    while (done < n) {
        int next = -1, min = 1e9;
        for (int i = 0; i < n; i++) {
            if (!visited[i] && requests[i] >= head) {
                int diff = requests[i] - head;
                if (diff < min) {
                    min = diff;
                    next = i;
                }
            }
        }

        if (next == -1) { // wrap around
            seek += abs((disk_size - 1) - head);
            head = 0;
            seek += (disk_size - 1); // wrap to 0
        } else {
            visited[next] = 1;
            seek += abs(requests[next] - head);
            head = requests[next];
            printf(" -> %d", head);
            done++;
        }
    }
    printf("\nTotal Seek Time: %d\n", seek);
    printf("Average Seek Time: %.2f\n", (float)seek / n);
    free(visited);
}

int main() {
	printf("\t\t* Simulation of disk scheduling algorithms *\n");
    int n, head, disk_size;

    printf("Enter number of requests: ");
    scanf("%d", &n);
    int requests[n];

    printf("Enter requests: ");
    for (int i = 0; i < n; i++) scanf("%d", &requests[i]);

    printf("Enter initial head position: ");
    scanf("%d", &head);

    printf("Enter disk size: ");
    scanf("%d", &disk_size);

    FCFS(requests, n, head);
    SSTF(requests, n, head);
    SCAN(requests, n, head, disk_size);
    CSCAN(requests, n, head, disk_size);
    printf("\nSaugat dahal\n");

    return 0;
}

