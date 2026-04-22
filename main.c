#include <stdio.h>
#include "process.h"
#include "scheduler.h"

// Function prototypes from input.c
int read_processes(const char *filename, Process *processes, int max);
void print_processes(Process *processes, int n);

int main() {
    Process processes[100];

    // Read processes from input file
    int n = read_processes("input/processes.txt", processes, 100);

    // Stop program if no processes were loaded
    if (n == 0) {
        printf("No processes loaded! Check input file.\n");
        return 1;
    }

    // Display loaded processes
    print_processes(processes, n);

    printf("\nStarting CPU Scheduling Simulation...\n");
    printf("========================================\n");

    // Display menu to user
    int choice;

    printf("\nChoose Scheduling Algorithm:\n");
    printf("1. FCFS\n");
    printf("2. SJF\n");
    printf("3. Round Robin\n");
    printf("4. Priority\n");
    printf("5. Run All\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    // Execute based on user choice
    switch (choice) {

        case 1:
            // Run FCFS only
            fcfs(processes, n);
            break;

        case 2:
            // Run SJF only
            sjf(processes, n);
            break;

        case 3: {
            // Run Round Robin with user-defined quantum
            int q;
            printf("Enter time quantum: ");
            scanf("%d", &q);
            round_robin(processes, n, q);
            break;
        }

        case 4:
            // Run Priority Scheduling only
            priority_scheduling(processes, n);
            break;

        case 5:
            // Run ALL algorithms sequentially

            // FCFS
            fcfs(processes, n);

            // Reset processes before next algorithm
            for (int i = 0; i < n; i++)
                reset_process(&processes[i]);

            printf("\n");

            // SJF
            sjf(processes, n);

            for (int i = 0; i < n; i++)
                reset_process(&processes[i]);

            printf("\n");

            // Round Robin (default quantum = 2)
            round_robin(processes, n, 2);

            for (int i = 0; i < n; i++)
                reset_process(&processes[i]);

            printf("\n");

            // Priority Scheduling
            priority_scheduling(processes, n);

            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}