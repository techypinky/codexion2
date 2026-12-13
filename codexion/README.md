*This project has been created as part of the 42 curriculum by zbakar.*

# Codexion

## Description

Codexion is a C concurrency simulation in which multiple coders compete for shared USB dongles in a circular workspace. Each coder is represented by a POSIX thread. To compile, a coder must acquire the two dongles located on their left and right. After compiling, the coder releases both dongles, then spends time debugging and refactoring before requesting dongles again.

The simulation models limited shared resources, request scheduling, dongle cooldown periods, and coder burnout deadlines. It supports two scheduling policies:

- **FIFO (First In, First Out):** requests are prioritized by the order in which they entered the queues.
- **EDF (Earliest Deadline First):** requests are prioritized by the coder's burnout deadline, calculated as `last_compile_start + time_to_burnout`.

The simulation stops when a coder burns out or when every coder has completed the required number of compile operations. If `number_of_compiles_required` is zero, all coders are considered finished and the simulation exits without running compile cycles.

## Instructions

### Requirements

- A C compiler (`cc`)
- POSIX threads support
- `make`

No external library or `libft` is required.

### Compilation

Build the program from the repository root:


`make`

The Makefile builds the `codexion` executable with:


`-Wall -Wextra -Werror -pthread`


Useful Makefile commands:

```
make        # Build the executable
make clean  # Remove object files
make fclean # Remove object files and the executable
make re     # Clean and rebuild
```

### Execution

The program requires exactly eight arguments:

```
./codexion number_of_coders time_to_burnout time_to_compile time_to_debug time_to_refactor number_of_compiles_required dongle_cooldown scheduler
```

| Argument | Description |
|---|---|
| `number_of_coders` | Number of coders and dongles. Must be greater than zero. |
| `time_to_burnout` | Maximum time in milliseconds between the beginning of the simulation or a coder's last compile start and the next compile start. |
| `time_to_compile` | Duration in milliseconds of a compile operation. A coder holds both dongles during this period. |
| `time_to_debug` | Duration in milliseconds of the debugging phase. |
| `time_to_refactor` | Duration in milliseconds of the refactoring phase. |
| `number_of_compiles_required` | Number of successful compile operations required from every coder before the simulation can stop normally. |
| `dongle_cooldown` | Time in milliseconds a dongle remains unavailable after being released. |
| `scheduler` | Scheduling policy: exactly `fifo` or `edf`. |

All numeric arguments must be non-negative decimal integers representable as an `int`. `number_of_coders` must be greater than zero. All eight arguments are mandatory.

### Examples

Run with FIFO scheduling:

`./codexion 5 800 200 200 200 3 50 fifo`

Run with EDF scheduling:

`./codexion 5 800 200 200 200 3 50 edf`


The output reports state changes in milliseconds from the start of the simulation. Each event follows the subject's format, for example:

```
0 1 has taken a dongle
0 1 has taken a dongle
0 1 is compiling
200 1 is debugging
400 1 is refactoring
```

A coder must acquire two dongles before the `is compiling` event. A burnout event is printed as:

```
<TIMESTAMP> <CODER_ID> burned out
```

## Blocking cases handled

- **Deadlock and Coffman's conditions:** A coder never keeps only one dongle while waiting indefinitely for the other. The program checks and reserves the pair as one operation while holding the simulation state mutex and both dongle mutexes. The state mutex serializes dongle-state operations, and when two dongle mutexes are locked, they are acquired in ascending dongle-ID order. This consistent ordering prevents circular lock ordering. A coder is not marked as owning one dongle while waiting for the other: both `is_used` flags are committed only after both dongles have been found available. Mutual exclusion is still required to protect each dongle, and dongles are released after the compile phase.
- **Duplicate dongle acquisition:** The `is_used` state of both dongles is checked and updated while the pair is locked. The state mutex serializes the reservation decision, so two coders cannot successfully reserve an overlapping pair at the same time.
- **Fair arbitration:** Every request receives a global sequence number and is inserted into the heaps of both neighbouring dongles. A request can acquire its pair only when it is at the top of both dongle heaps and both dongles are available. Both heaps use the same ordering rule. FIFO compares request sequence numbers. EDF compares the stored absolute burnout deadlines, then request sequence numbers, then coder IDs to make ties deterministic.
- **Starvation and EDF liveness:** The common ordering across all dongle heaps ensures that a request that is globally highest priority is also first in both of its dongle queues. There are finitely many coders and each coder has at most one pending request. After a coder successfully starts compiling, its next deadline is updated to the new compile start time plus the burnout interval; this prevents an already-served request from retaining an old deadline indefinitely. With finite compile and cooldown durations, the scheduling policy is designed to let waiting requests progress. Avoiding burnout additionally depends on the timing parameters being feasible, as specified by the assignment.
- **Cooldown:** When a coder releases its dongles, each dongle receives a `cooldown_end` timestamp. A waiting coder must check that both cooldown timestamps have passed before reserving the pair.
- **Burnout detection:** A separate monitor thread checks unfinished coders against their deadlines. It uses a timed condition-variable wait with a short polling interval and stops the simulation when a deadline is reached. The burnout message is emitted by the monitor while the simulation state is protected. The subject requires the message within 10 ms of the actual burnout time; observed timing can still be affected by operating-system scheduling.
- **Log serialization:** A dedicated output mutex protects each complete log message so concurrent threads cannot interleave output lines.
- **Single-coder case:** With one coder, the circular arrangement contains one dongle, not two distinct dongles. The implementation handles this case separately and waits for the monitor rather than attempting to acquire the same dongle twice.
- **Completion:** The monitor also checks whether every coder has reached the required compile count. The simulation stops when all coders are finished or when a burnout is detected.

## Thread synchronization mechanisms

The implementation uses POSIX threads, mutexes, and a condition variable to coordinate the coder threads and the monitor thread.

- **Coder threads (`pthread_t`):** One thread is created for each coder. Each thread performs its compile, debug, and refactor phases and requests its two adjacent dongles when it is ready to compile again.
- **`state_mutex`:** Protects shared simulation state, including the stop flag, coder counters and deadlines, request sequence allocation, and the pair-reservation procedure. The monitor uses the same mutex when checking deadlines and changing the simulation state.
- **Per-dongle mutexes:** Each dongle has its own mutex protecting its `is_used` flag, cooldown timestamp, and heap data. When a pair is locked, the mutexes are acquired in ascending dongle-ID order.
- **`printf_mutex`:** Protects log output so one complete state message is written at a time.
- **`state_cond`:** A condition variable used by coders and the monitor to wait for state changes or timed wake-ups instead of continuously polling without blocking.
- **Custom event (`t_event`):** The event contains a generation counter protected by `state_mutex`. A thread records the current generation before waiting. A notification increments the generation and broadcasts `state_cond`. The waiter checks the generation and stop flag again after waking. This lets worker threads notify the monitor and other waiters when relevant shared state changes, while avoiding a lost notification between checking a condition and entering the wait.

For example, when a coder enqueues a request, reserves or releases dongles, updates its compile count, or changes its deadline, it notifies the event while holding `state_mutex`. The monitor wakes and re-checks the protected state. When a coder attempts to reserve two dongles, it checks both queue heads and both dongle states before marking either dongle as used. These coordinated checks prevent conflicting reservations and data races on the shared state.

## Resources

- Codexion subject provided with the assignment — project requirements and expected behaviour.
- [POSIX threads overview](https://man7.org/linux/man-pages/man7/pthreads.7.html) — threads and synchronization concepts.
- [POSIX condition variables](https://man7.org/linux/man-pages/man3/pthread_cond_wait.3p.html) — condition-variable waiting and signalling.
- [POSIX mutex lock](https://man7.org/linux/man-pages/man3/pthread_mutex_lock.3p.html) — mutex locking semantics.
- [gettimeofday](https://man7.org/linux/man-pages/man2/gettimeofday.2.html) — wall-clock time measurement used for simulation timestamps.
- [Binary heap](https://en.wikipedia.org/wiki/Binary_heap) — data structure used to implement the scheduling priority queues.

### AI usage

AI tools were used as support during development for interpreting the assignment requirements, discussing synchronization and scheduling approaches, reviewing parts of the implementation, proposing test scenarios, and drafting and reviewing this documentation.