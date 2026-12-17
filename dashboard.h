#ifndef DASHBOARD_H
#define DASHBOARD_H
#include "metrics.h"
void printTable(const Process p[], int n);
void printGantt(const Process p[], int n);
void printMetrics(Metrics m);
void displayComparison(Metrics existing, Metrics proposed);
#endif
