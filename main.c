#include <stdio.h>
#include "process.h"
#include "input.h"
#include "existing.h"
#include "proposed.h"
#include "metrics.h"
#include "dashboard.h"

int main(void)
{
    int n;
    Process original[MAX_PROCESSES];
    Process existing[MAX_PROCESSES];
    Process proposed[MAX_PROCESSES];

    printf("========================================\n");
    printf("ADAPTIVE PRIORITY SCHEDULER PROJECT\n");
    printf("========================================\n");
    if (!readInt("Enter Number of Processes (1-100): ", 1, MAX_PROCESSES, &n) ||
        !inputProcesses(original, n)) return 1;

    copyProcesses(existing, original, n);
    copyProcesses(proposed, original, n);
    simulateExisting(existing, n);
    simulateProposed(proposed, n);
    Metrics e = calculateMetrics(existing, n);
    Metrics p = calculateMetrics(proposed, n);

    printf("\n=========== EXISTING ALGORITHM RESULTS ===========\n");
    printf("Fixed Aging Threshold Used: %d\n", FIXED_AGING_THRESHOLD);
    printTable(existing, n);
    printGantt(existing, n);
    printMetrics(e);

    printf("\n=========== PROPOSED ALGORITHM RESULTS ===========\n");
    printf("Dynamic Aging Threshold Used: %d\n", dynamicThreshold(n));
    printTable(proposed, n);
    printGantt(proposed, n);
    printMetrics(p);

    displayComparison(e, p);
    return 0;
}
