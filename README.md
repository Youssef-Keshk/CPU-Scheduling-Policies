# CPU Scheduling Simulator (C++)

A personal C++ project that simulates and visualizes classic **CPU scheduling algorithms**.  
The program supports both **timeline visualization** and **statistical analysis**, closely matching textbook-style scheduling traces and tables.

---

## ✨ Features

- Implements **8 CPU scheduling algorithms**
- Supports **trace visualization** (Gantt-style timelines)
- Supports **statistics mode** (turnaround time, waiting time, etc.)
- Strictly follows a defined input/output format for automated testing
- Includes **Makefile** and **Dockerfile** for easy build and portability

---

## 🧠 Implemented Scheduling Algorithms

| ID | Algorithm |
|----|----------|
| 1  | FCFS – First Come First Serve |
| 2  | RR – Round Robin (configurable quantum) |
| 3  | SPN – Shortest Process Next |
| 4  | SRT – Shortest Remaining Time |
| 5  | HRRN – Highest Response Ratio Next |
| 6  | FB-1 – Feedback (all queues with q = 1) |
| 7  | FB-2ⁱ – Feedback (queues with q = 2ⁱ) |
| 8  | Aging Scheduler |

---

## 📥 Input Format

Input is read **from stdin**, making it easy to test using redirection or piping.

### General Structure
| Line | Role |
|----|----------|
1 | trace / stats
2 | comma-separated list of scheduling policies
3 | last simulation time
4 | number of processes
5+ | process definition


### Line 1 – Mode
- `trace`: visualizes process execution over time
- `stats`: prints scheduling statistics

### Line 2 – Scheduling Policies
Each policy is represented by a number:

- Example:
`2-4,5,8-1`

- `2-4` → Round Robin with quantum = 4  
- `8-1` → Aging with quantum = 1

### Line 5+ – Process Description

For algorithms **1–7**:

`<ProcessName>,<ArrivalTime>,<ServiceTime>`


For **Aging (8)**:

`<ProcessName>,<ArrivalTime>,<InitialPriority>`

---

## 📤 Output Format

All output is written to **stdout**.

### Trace Mode
- `*` → process running
- `.` → process ready but not running

### Stats Mode
- Outputs scheduling statistics in table format

⚠️ **Important:**  
The output format is **strictly enforced**. Any deviation will cause test failures.

---

## 🛠 Build Instructions

### Compile Using Makefile
```bash
make
```
This produces an executable named: `./lab7`

---

## ▶️ Running the Program

The program reads input from **stdin** and writes output to **stdout**.

### Using Input Redirection
```bash
./lab7 < 01a-input.txt
```

### Using Pipes
```bash
cat 01a-input.txt | ./lab7
```

---

## ✅ Verifying Output

To verify correctness, compare your program’s output with the expected output using `diff`:

```bash
cat 01a-input.txt | ./lab7 | diff 01a-output.txt -
cat 01b-input.txt | ./lab7 | diff 01b-output.txt -
```

If the command produces no output, the test case passes successfully.

---

## 🧓 Aging Scheduling Policy (Xinu-Style)
This project includes an implementation inspired by Xinu’s aging scheduler, designed to prevent starvation.

### Aging Rules

On each scheduling event:
1. The priority of the currently running process is reset to its initial priority

2. The priorities of all ready processes are increased by 1

3. The scheduler selects the highest-priority eligible process

4. Round-robin scheduling is used when priorities are equal

5. This ensures fairness while preserving priority-based scheduling.

---

## 🐳 Docker Hub Image

A pre-built Docker image is available on Docker Hub, so you can run the simulator without building it locally.

- **Image name:** `youssefkeshk/lab7`
- **Docker Hub:** [youssefkeshk/lab7](https://hub.docker.com/r/youssefkeshk/lab7)

### Pull the Image
```bash
docker pull youssefkeshk/lab7
```

### Run the Container
```bash
docker run -i youssefkeshk/lab7 < 01a-input.txt
```

