#include <stdio.h>

struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
};

int main() {
	printf("\t\t*Process scheduling RR*\n");
    int n, quantum, time = 0, i, remain, flag = 0;
    struct Process p[10];

    printf("Enter number of processes: ");
    scanf("%d", &n);
    remain = n;

    for (i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter Arrival Time and Burst Time for Process %d: ", p[i].pid);
        scanf("%d%d", &p[i].arrival_time, &p[i].burst_time);
        p[i].remaining_time = p[i].burst_time;
    }

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    printf("\nProcess Execution Order:\n");

    while (remain != 0) {
        flag = 0;
        for (i = 0; i < n; i++) {
            if (p[i].arrival_time <= time && p[i].remaining_time > 0) {
                flag = 1;
                if (p[i].remaining_time <= quantum) {
                    time += p[i].remaining_time;
                    p[i].remaining_time = 0;
                    p[i].completion_time = time;
                    p[i].turnaround_time = p[i].completion_time - p[i].arrival_time;
                    p[i].waiting_time = p[i].turnaround_time - p[i].burst_time;
                    remain--;
                    printf("P%d ", p[i].pid);
                } else {
                    p[i].remaining_time -= quantum;
                    time += quantum;
                    printf("P%d ", p[i].pid);
                }
            }
        }
        if (flag == 0)
            time++;
    }

    float avg_waiting = 0, avg_turnaround = 0;
    printf("\n\nPID\tArrival\tBurst\tCompletion\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        avg_waiting += p[i].waiting_time;
        avg_turnaround += p[i].turnaround_time;
        printf("%d\t%d\t%d\t%d\t\t%d\t%d\n", 
               p[i].pid, p[i].arrival_time, p[i].burst_time,
               p[i].completion_time, p[i].waiting_time, p[i].turnaround_time);
    }

    printf("\nAverage Waiting Time: %.2f", avg_waiting / n);
    printf("\nAverage Turnaround Time: %.2f\n", avg_turnaround / n);
    printf("saugat dahal");

    return 0;
}

