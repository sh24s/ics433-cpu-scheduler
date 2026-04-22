#include <stdio.h>
#include <limits.h>
#include "process.h"

void fcfs(Process *processes, int n) {
    int current_time = 0;
    int completed = 0;
    int visited[100] = {0};   // Track finished processes

    Process p[100];

    // Copy original processes
    for (int i = 0; i < n; i++) {
        p[i] = processes[i];
    }

    printf("\n========================================\n");
    printf("FCFS Scheduling (First Come First Served)\n");
    printf("========================================\n");
    printf("\nGantt Chart:\n");
    printf("----------------------------------------\n");

    while (completed < n) {
        int next = -1;

        // Select first arrived process not completed
        for (int i = 0; i < n; i++) {
            if (!visited[i] && p[i].arrival_time <= current_time) {
                next = i;
                break;
            }
        }

        // If no process available, CPU stays idle
        if (next == -1) {
            int next_arrival = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!visited[i] && p[i].arrival_time < next_arrival) {
                    next_arrival = p[i].arrival_time;
                }
            }

            printf("| IDLE [%d-%d] ", current_time, next_arrival);
            current_time = next_arrival;
            continue;
        }

        // Record first response time
        if (p[next].start_time == -1) {
            p[next].start_time = current_time;
            p[next].response_time =
                p[next].start_time - p[next].arrival_time;
        }

        // Execute selected process
        printf("| P%d [%d-%d] ",
               p[next].pid,
               current_time,
               current_time + p[next].burst_time);

        current_time += p[next].burst_time;

        // Calculate metrics
        p[next].completion_time = current_time;
        p[next].turnaround_time =
            p[next].completion_time - p[next].arrival_time;
        p[next].waiting_time =
            p[next].turnaround_time - p[next].burst_time;

        visited[next] = 1;
        completed++;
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