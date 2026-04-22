# CPU Scheduling Simulator

## Project Overview
This project implements a CPU Scheduling Simulator in C that demonstrates how different scheduling algorithms manage process execution in an operating system.

The simulator reads process data from a file and applies scheduling algorithms to compute performance metrics and visualize execution using a Gantt Chart.


## Project Structure
cpu-scheduler/
│
├── input/
│   └── processes.txt
│
├── src/
│   ├── main.c
│   ├── input.c
│   ├── fcfs.c
│   ├── sjf.c
│   ├── rr.c
│   ├── priority.c
│   ├── process.h
│   ├── scheduler.h
│
├── README.md


## Implemented Algorithms
- First Come First Serve (FCFS)
- Shortest Job First (SJF - Non-Preemptive)
- Round Robin (RR)
- Priority Scheduling (Non-Preemptive)


## Features
- Reads input from a file (`input/processes.txt`)

- Calculates:
  - Waiting Time (WT)
  - Turnaround Time (TAT)
  - Response Time (RT)

- Displays:
  - Process table
  - Gantt Chart

- Computes:
  - Average Waiting Time
  - Average Turnaround Time

- Supports configurable time quantum (for Round Robin)