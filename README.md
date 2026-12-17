# Adaptive Priority CPU Scheduler

An Operating Systems mini-project in C that compares non-preemptive priority scheduling with fixed aging against workload-size-based adaptive aging. Both algorithms use the same process inputs and FCFS tie-breaking (earlier arrival, then lower PID).

## Run in GitHub Codespaces

1. Open the repository on GitHub and select **Code → Codespaces → Create codespace on main**.
2. Open the terminal. From the repository root, run:

```bash
make
./scheduler
```

Alternatively, without Make:

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic *.c -o scheduler
./scheduler
```

GCC and Make are required for the Makefile method. The same commands work on Linux, WSL and other environments with these tools. On Windows with MinGW GCC, use `gcc -std=c11 *.c -o scheduler.exe` and run `./scheduler.exe` in PowerShell.

## Sample demonstration

Run the included sample:

```bash
./scheduler < sample_input.txt
```

Or enter one integer per prompt. The first input is the process count (1–100), followed by arrival time, burst time and priority for each process. Priority 1 is highest. Arrival time must be nonnegative; burst time and priority must be positive. Each numeric process attribute is limited to 1,000,000 to keep time calculations within safe bounds.

| PID | Arrival | Burst | Priority |
|---|---:|---:|---:|
| P1 | 0 | 16 | 1 |
| P2 | 0 | 6 | 4 |
| P3 | 0 | 3 | 3 |
| P4 | 4 | 5 | 2 |
| P5 | 6 | 4 | 5 |

Expected comparison:

| Metric | Existing | Proposed |
|---|---:|---:|
| Aging interval | 10 | 15 |
| Average waiting time | 16.20 | 15.80 |
| Average turnaround time | 23.00 | 22.60 |
| Average response time | 16.20 | 15.80 |
| Maximum waiting time | 24 | 24 |
| Long-wait processes | 0 | 0 |
| Total promotions | 7 | 4 |
| CPU utilization | 100% | 100% |

The proposed algorithm has lower average waiting time for this particular workload; this is not guaranteed for all inputs.

## Algorithm

| Workload size | Existing aging interval | Proposed aging interval |
|---|---:|---:|
| 1–9 processes | 10 | 15 |
| 10–30 processes | 10 | 10 |
| 31–100 processes | 10 | 5 |

At each dispatch, calculate `earned = floor((current time - arrival time) / aging interval)` for each ready process. Its effective priority is `max(1, initial priority - earned)`. The process with the lowest effective priority number runs to completion. Equal priorities are resolved by arrival time and PID. If the ready queue is empty, advance to the next arrival. Repeat until all processes finish.

The proposed threshold is chosen once from the total number of processes; it is not recomputed from the changing ready-queue size. The original three-promotion limit was removed so a process can eventually reach priority 1 and so the comparison isolates the effect of aging intervals. Each waiting interval is counted only once. Both algorithms use O(n²) time and O(n) auxiliary space for scheduling.

## Performance metrics

- Waiting time (WT) = start time − arrival time.
- Turnaround time (TAT) = completion time − arrival time.
- Response time (RT) = first start time − arrival time; equals WT for this non-preemptive simulator.
- CPU utilization = total burst time / finish time × 100 (measured from time zero).
- Throughput = completed processes / finish time.
- Long-wait count = number of processes with WT > 30 time units, a configurable common threshold in `process.h`. It is a starvation-risk proxy, not proof of actual indefinite starvation.
- Promotions = total effective priority reductions earned before dispatch.

The program also shows Gantt intervals, idle intervals and a comparison table. All processes in the finite workload eventually complete. This is a scheduling simulation, not a kernel scheduler; context-switch overhead, preemption and ongoing arrivals beyond the input list are not modeled. Aging does not universally improve mean waiting time.

## Files

| File | Responsibility |
|---|---|
| `main.c` | Program flow and comparison |
| `process.h` | Process structure and limits |
| `input.c`, `input.h` | Validated input and copies |
| `existing.c`, `existing.h` | Fixed aging policy |
| `proposed.c`, `proposed.h` | Adaptive aging policy |
| `scheduler.c`, `scheduler.h` | Shared non-preemptive scheduling engine |
| `metrics.c`, `metrics.h` | Performance calculations |
| `dashboard.c`, `dashboard.h` | Tables and text Gantt chart |
| `Makefile` | Build, run, test and clean commands |
| `sample_input.txt` | Ready-to-run demonstration |
| `tests/test_scheduler.py` | Regression tests (Python 3) |
| `.gitignore` | Excludes compiled artifacts |

## Tests

```bash
make test
```

This verifies both algorithms against a separate reference implementation, covering threshold boundaries, idle periods, tie-breaking, repeated-aging regression, 100-process workloads, maximum input values and invalid inputs. Python 3 is needed only for these optional tests. `make clean` removes compiled artifacts.
