#include "proposed.h"
#include "scheduler.h"

/* Choose the aging interval once, based on total workload size. */
int dynamicThreshold(int n)
{
    if (n < 10) return 15;
    if (n <= 30) return 10;
    return 5;
}

void simulateProposed(Process p[], int n)
{
    simulateWithAging(p, n, dynamicThreshold(n));
}
