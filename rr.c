#include <stdio.h>
#include "scheduler.h"

void round_robin(Process *processes, int n, int quantum) {
    Process p[100];
    int queue[100];
    int front = 0, rear = 0;
    int in_queue[100] = {0};   // Track processes currently in queue

    int current_time = 0;
    int completed = 0;

    // Copy and reset processes before scheduling
    for (int i = 0; i < n; i++) {
        p[i] = processes[i];
        reset_process(&p[i]);
    }

    printf("\n========================================\n");
    printf("Round Robin Scheduling (Quantum = %d)\n", quantum);
    printf("========================================\n");

    printf("\nGantt Chart:\n");
    printf("----------------------------------------\n");

    while (completed < n) {
        // Add all arrived processes to ready queue
        for (int i = 0; i < n; i++) {
            if (!p[i].finished && p[i].arrival_time <= current_time && !in_queue[i]) {
                queue[rear++] = i;
                in_queue[i] = 1;
            }
        }

        // If queue is empty, CPU stays idle
        if (front == rear) {
            printf("| IDLE [%d-%d] ", current_time, current_time + 1);
            current_time++;
            continue;
        }

        // Get next process from queue
        int idx = queue[front++];
        in_queue[idx] = 0;

        // Record response time when process runs لأول مرة
        if (p[idx].start_time == -1) {
            p[idx].start_time = current_time;
            p[idx].response_time = p[idx].start_time - p[idx].arrival_time;
        }

        // Execute process for quantum or remaining time
        int exec_time;
        if (p[idx].remaining_time > quantum)
            exec_time = quantum;
        else
            exec_time = p[idx].remaining_time;

        printf("| P%d [%d-%d] ",
               p[idx].pid,
               current_time,
               current_time + exec_time);

        current_time += exec_time;
        p[idx].remaining_time -= exec_time;

        // Add newly arrived processes after execution
        for (int i = 0; i < n; i++) {
            if (!p[i].finished && p[i].arrival_time <= current_time && !in_queue[i] && i != idx) {
                int already_in_old_queue = 0;

                for (int j = front; j < rear; j++) {
                    if (queue[j] == i) {
                        already_in_old_queue = 1;
                        break;
                    }
                }

                if (!already_in_old_queue) {
                    queue[rear++] = i;
                    in_queue[i] = 1;
                }
            }
        }

        // Re-add process if not finished yet
        if (p[idx].remaining_time > 0) {
            queue[rear++] = idx;
            in_queue[idx] = 1;
        } else {
            // Process completed
            p[idx].completion_time = current_time;
            p[idx].turnaround_time =
                p[idx].completion_time - p[idx].arrival_time;
            p[idx].waiting_time =
                p[idx].turnaround_time - p[idx].burst_time;
            p[idx].finished = 1;
            completed++;
        }
    }

    printf("|\n");
    printf("----------------------------------------\n");

    printf("\nProcess Statistics:\n");
    printf("========================================\n");
    printf("PID\tArrival\tBurst\tStart\tComp\tTAT\tWaiting\tResponse\n");
    printf("----------------------------------------\n");

    float total_tat = 0, total_waiting = 0;

    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid,
               p[i].arrival_time,
               p[i].burst_time,
               p[i].start_time,
               p[i].completion_time,
               p[i].turnaround_time,
               p[i].waiting_time,
               p[i].response_time);

        total_tat += p[i].turnaround_time;
        total_waiting += p[i].waiting_time;
    }

    // Print average results
    printf("----------------------------------------\n");
    printf("Average Turnaround Time: %.2f\n", total_tat / n);
    printf("Average Waiting Time: %.2f\n", total_waiting / n);
    printf("========================================\n");
}