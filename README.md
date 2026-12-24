# Multithreaded Priority-Based Task Scheduler

## Project Overview

A C++17-based task scheduling system that implements priority-based scheduling and concurrent task execution using a fixed-size thread pool.

## Features

- Priority-based task scheduling
- FIFO scheduling for equal-priority tasks
- Configurable worker threads
- Thread-safe task queue
- Mutex-based synchronization
- Condition variable-based coordination
- Graceful worker shutdown
- Execution time measurement

## Technologies Used

- C++17
- Standard Template Library (STL)
- Multithreading
- Operating Systems
- Object-Oriented Programming
- Data Structures and Algorithms

## Core Components

| Component | Purpose |
|---|---|
| Priority Queue | Select highest-priority task |
| Thread Pool | Execute multiple tasks concurrently |
| Mutex | Protect shared resources |
| Condition Variable | Coordinate worker threads |
| Chrono | Measure execution time |

## Working Principle

1. Read tasks with their priorities and simulated durations.
2. Insert tasks into a priority queue.
3. Create a configurable number of worker threads.
4. Dispatch tasks according to priority and arrival order.
5. Secure shared resources using synchronization.
6. Record task completion and total execution time.

## Compilation

```bash
g++ -std=c++17 -O2 -pthread pool.cpp -o pool
```

## Execution

Run with one worker:

```bash
./pool 1 < jobs.txt
```

Run with two workers:

```bash
./pool 2 < jobs.txt
```

Run with four workers:

```bash
./pool 4 < jobs.txt
```

## Sample Input

```text
1 20
3 80
3 10
2 10
```

Each line contains a task priority and simulated duration in milliseconds.

## Expected Dispatch Order

```text
dispatch 2 3 4 1
```

Task completion order and execution time may vary with concurrent execution.

## Testing

- Priority ordering verification
- FIFO tie-breaking verification
- Completion of all submitted tasks
- Comparison of different worker counts

## Scope and Limitations

The project uses simulated waiting workloads to demonstrate thread coordination. The measured speedup does not represent CPU-intensive application performance.

## Performance Analysis

| Worker Threads | Execution Time | Speedup |
|---|---|---|
| 1 | 120.476 ms | 1.00x |
| 2 | 80.201 ms | 1.50x |
| 4 | 80.744 ms | 1.49x |

### Key Results

- Achieved 33.43% reduction in execution time using two worker threads.
- Successfully verified priority-based dispatch and task completion.
- Automated compilation and testing using GitHub Actions.

These results represent a single execution using simulated waiting workloads. Performance may vary across systems.

## Future Improvements

- Real-time task submission
- Task dependencies
- Dynamic thread pool scaling
- Exception handling for arbitrary tasks
