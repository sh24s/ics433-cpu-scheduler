#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"

// FCFS scheduling algorithm
void fcfs(Process *processes, int n);

// SJF Non-Preemptive scheduling algorithm
void sjf(Process *processes, int n);

// Round Robin scheduling algorithm
void round_robin(Process *processes, int n, int quantum);

// Priority Non-Preemptive scheduling algorithm
void priority_scheduling(Process *processes, int n);

#endif