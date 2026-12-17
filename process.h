#ifndef PROCESS_H
#define PROCESS_H

#define MAX_PROCESSES 100
#define MAX_INPUT_VALUE 1000000
#define FIXED_AGING_THRESHOLD 10
#define LONG_WAIT_LIMIT 30

typedef struct {
    int pid;
    int arrival;
    int burst;
    int priority;
    int initialPriority;
    int finalPriority;
    int start;
    int completion;
    int waiting;
    int turnaround;
    int promotions;
} Process;

#endif
