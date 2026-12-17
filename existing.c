#include "existing.h"
#include "scheduler.h"

void simulateExisting(Process p[], int n)
{
    simulateWithAging(p, n, FIXED_AGING_THRESHOLD);
}
