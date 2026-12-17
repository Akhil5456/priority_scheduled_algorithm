#include <stdio.h>
#include "dashboard.h"

void printTable(const Process p[], int n)
{
    printf("\nPID\tAT\tBT\tIP\tFP\tST\tCT\tWT\tTAT\tRT\tPROM\n");
    printf("-------------------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].initialPriority,
               p[i].finalPriority, p[i].start, p[i].completion, p[i].waiting,
               p[i].turnaround, p[i].start - p[i].arrival, p[i].promotions);
    }
}

/* Print intervals in execution order, including initial and later idle gaps. */
void printGantt(const Process p[], int n)
{
    int shown[MAX_PROCESSES] = {0};
    int time = 0;
    printf("\nGantt chart (start-end):\n");
    for (int j = 0; j < n; j++) {
        int next = -1;
        for (int i = 0; i < n; i++) {
            if (!shown[i] && (next == -1 || p[i].start < p[next].start)) next = i;
        }
        if (time < p[next].start) printf("[%d-%d IDLE] ", time, p[next].start);
        printf("[%d-%d P%d] ", p[next].start, p[next].completion, p[next].pid);
        if ((j + 1) % 5 == 0) printf("\n");
        time = p[next].completion;
        shown[next] = 1;
    }
    printf("\n");
}

void printMetrics(Metrics m)
{
    printf("\nAverage Waiting Time    : %.2f\n", m.avgWT);
    printf("Average Turnaround Time : %.2f\n", m.avgTAT);
    printf("Average Response Time   : %.2f\n", m.avgRT);
    printf("Maximum Waiting Time    : %d\n", m.maxWT);
    printf("Long-wait Processes (> %d): %d\n", LONG_WAIT_LIMIT, m.longWaitCount);
    printf("Total Promotions        : %lld\n", m.promotions);
    printf("CPU Utilization         : %.2f%%\n", m.utilization);
    printf("Throughput              : %.4f processes/unit\n", m.throughput);
    printf("CPU Idle Time           : %d\n", m.idleTime);
    printf("Finish Time             : %d\n", m.finishTime);
}

void displayComparison(Metrics e, Metrics p)
{
    printf("\n================ BEFORE VS AFTER COMPARISON ================\n");
    printf("%-30s %12s %12s\n", "Metric", "Existing", "Proposed");
    printf("%-30s %12.2f %12.2f\n", "Avg Waiting Time", e.avgWT, p.avgWT);
    printf("%-30s %12.2f %12.2f\n", "Avg Turnaround Time", e.avgTAT, p.avgTAT);
    printf("%-30s %12.2f %12.2f\n", "Avg Response Time", e.avgRT, p.avgRT);
    printf("%-30s %12d %12d\n", "Maximum Waiting Time", e.maxWT, p.maxWT);
    printf("%-30s %12d %12d\n", "Long-wait Processes", e.longWaitCount, p.longWaitCount);
    printf("%-30s %12lld %12lld\n", "Promotions", e.promotions, p.promotions);
    printf("%-30s %12.2f %12.2f\n", "CPU Utilization (%)", e.utilization, p.utilization);
    printf("%-30s %12.4f %12.4f\n", "Throughput", e.throughput, p.throughput);
    if (p.avgWT < e.avgWT) printf("\nProposed scheduling reduced average waiting time for this workload.\n");
    else if (p.avgWT > e.avgWT) printf("\nExisting scheduling had lower average waiting time for this workload.\n");
    else printf("\nBoth algorithms had the same average waiting time for this workload.\n");
    printf("Long-wait count is a starvation-risk indicator, not proof of starvation.\n");
}
