#ifndef INPUT_H
#define INPUT_H
#include "process.h"
int readInt(const char *prompt, int min, int max, int *value);
int inputProcesses(Process p[], int n);
void copyProcesses(Process dst[], const Process src[], int n);
#endif
