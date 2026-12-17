#include "metrics.h"

Metrics calculateMetrics(const Process p[], int n)
{
    Metrics m = {0};
    int busyTime = 0;
    if (n <= 0) return m;

    for (int i = 0; i < n; i++) {
        m.avgWT += p[i].waiting;
        m.avgTAT += p[i].turnaround;
        m.avgRT += p[i].start - p[i].arrival;
        m.promotions += p[i].promotions;
        busyTime += p[i].burst;
        if (p[i].waiting > m.maxWT) m.maxWT = p[i].waiting;
        if (p[i].waiting > LONG_WAIT_LIMIT) m.longWaitCount++;
        if (p[i].completion > m.finishTime) m.finishTime = p[i].completion;
    }
    m.avgWT /= n;
    m.avgTAT /= n;
    m.avgRT /= n;
    m.idleTime = m.finishTime - busyTime;
    if (m.finishTime > 0) {
        m.utilization = 100.0 * busyTime / m.finishTime;
        m.throughput = (double)n / m.finishTime;
    }
    return m;
}
