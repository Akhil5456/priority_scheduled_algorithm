#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include "input.h"

/* Read one integer per line; reject invalid or out-of-range input. */
int readInt(const char *prompt, int min, int max, int *value)
{
    char line[128], *end;
    long number;
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(line, sizeof line, stdin)) {
        fprintf(stderr, "\nInput ended unexpectedly.\n");
        return 0;
    }
    if (!strchr(line, '\n') && !feof(stdin)) {
        fprintf(stderr, "\nInput line too long.\n");
        return 0;
    }
    errno = 0;
    number = strtol(line, &end, 10);
    if (end == line || errno == ERANGE) {
        fprintf(stderr, "\nEnter a valid integer.\n");
        return 0;
    }
    while (isspace((unsigned char)*end)) end++;
    if (*end != '\0' || number < min || number > max) {
        fprintf(stderr, "\nInvalid input: enter an integer from %d to %d.\n", min, max);
        return 0;
    }
    *value = (int)number;
    return 1;
}

int inputProcesses(Process p[], int n)
{
    for (int i = 0; i < n; i++) {
        p[i] = (Process){0};
        p[i].pid = i + 1;
        printf("\nProcess %d\n", p[i].pid);
        if (!readInt("Arrival Time: ", 0, MAX_INPUT_VALUE, &p[i].arrival) ||
            !readInt("Burst Time: ", 1, MAX_INPUT_VALUE, &p[i].burst) ||
            !readInt("Priority (1 = Highest): ", 1, MAX_INPUT_VALUE, &p[i].priority))
            return 0;
        p[i].initialPriority = p[i].priority;
        p[i].finalPriority = p[i].priority;
    }
    return 1;
}

void copyProcesses(Process dst[], const Process src[], int n)
{
    for (int i = 0; i < n; i++) dst[i] = src[i];
}
