#include "scheduler.h"

/* Shared non-preemptive priority scheduler. Lower number = higher priority. */
void simulateWithAging(Process p[], int n, int threshold)
{
    int done[MAX_PROCESSES] = {0};
    int currentTime = 0;
    int completed = 0;

    while (completed < n) {
        int selected = -1;
        int nextArrival = -1;

        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
            if (p[i].arrival > currentTime) {
                if (nextArrival == -1 || p[i].arrival < nextArrival)
                    nextArrival = p[i].arrival;
                continue;
            }

            /* Derive total earned promotions from elapsed waiting time.
               Never count the same waiting period twice. */
            int earned = (currentTime - p[i].arrival) / threshold;
            int maxPromotions = p[i].initialPriority - 1;
            p[i].promotions = earned < maxPromotions ? earned : maxPromotions;
            p[i].priority = p[i].initialPriority - p[i].promotions;

            /* FCFS tie-break: earlier arrival, then lower PID. */
            if (selected == -1 || p[i].priority < p[selected].priority ||
                (p[i].priority == p[selected].priority &&
                 (p[i].arrival < p[selected].arrival ||
                  (p[i].arrival == p[selected].arrival && p[i].pid < p[selected].pid))))
                selected = i;
        }

        if (selected == -1) {
            currentTime = nextArrival; /* Jump across CPU idle periods. */
            continue;
        }

        p[selected].start = currentTime;
        currentTime += p[selected].burst;
        p[selected].completion = currentTime;
        p[selected].turnaround = currentTime - p[selected].arrival;
        p[selected].waiting = p[selected].start - p[selected].arrival;
        p[selected].finalPriority = p[selected].priority;
        done[selected] = 1;
        completed++;
    }
}
