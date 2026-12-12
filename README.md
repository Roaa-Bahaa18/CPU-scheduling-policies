# CPU-scheduling-policies

A single C/C++ program that simulates and visualizes the following CPU scheduling policies:

| # | Policy | Input form |
|---|--------|------------|
| 1 | FCFS (First Come First Serve) | `1` |
| 2 | RR (Round Robin) | `2-q` (for example `2-4` is q = 4) |
| 3 | SPN (Shortest Process Next) | `3` |
| 4 | SRT (Shortest Remaining Time) | `4` |
| 5 | HRRN (Highest Response Ratio Next) | `5` |
| 6 | FB-1 (Feedback, all queues q = 1) | `6` |
| 7 | FB-2i (Feedback, queue i has q = 2^i) | `7` |
| 8 | Aging | `8-q` (for example `8-1` is q = 1) |

## Compile

From the project folder (the one containing the `Makefile`):

```bash
make
```

This produces the binary `lab6` in the same folder.

## Run

The program reads from **stdin** and writes to **stdout**. Use input redirection:

```bash
./lab6 < testcases/01a-input.txt
```

or pipe the input:

```bash
cat testcases/01a-input.txt | ./lab6
```


## Testing

Compare one test case against its expected output (no output means they match):

```bash
cat testcases/01a-input.txt | ./lab6 | diff testcases/01a-output.txt -
```
Run all test cases at once:

```bash
chmod +x test.sh
./test.sh
```
It prints the number of passed and failed cases and lists the names of the failing ones.

Note that to run test.sh all testcases must reside in a folder named testcases in the same directory as the project files(Makefile,cpu_scheduling.cpp).

## Input format

```
trace                  <- "trace" (timeline) or "stats" (statistics table)
6                      <- comma-separated policies, e.g. 1,2-4,3 (see table above)
20                     <- last instant of the simulation
5                      <- number of processes
A,0,3                  <- name, arrival time, service time
B,2,6
C,4,4
D,6,5
E,8,2
```

For policy 8 (Aging) the third value of each process line is the **priority** instead of the service time.

## Output

- `trace`: a timeline per policy. `*` means the process is running, `.` means it is in the ready queue, and a blank means it has not arrived or has finished.
- `stats`: a table per policy with arrival, service, finish, turnaround, normalized turnaround, and the mean of each.