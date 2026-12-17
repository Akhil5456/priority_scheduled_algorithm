#ifndef METRICS_H
#define METRICS_H
#include "process.h"

typedef struct {
    double avgWT;
    double avgTAT;
    double avgRT;
    double utilization;
    double throughput;
    int maxWT;
    int longWaitCount;
    long long promotions;
    int finishTime;
    int idleTime;
} Metrics;

Metrics calculateMetrics(const Process p[], int n);
#endif
