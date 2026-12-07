*This project has been created as part of the 42 curriculum by lbalderr.*

# Codexion
<p align="center">
  <img src="./img/dining_engineers.jpeg" alt="Dining Software Engineers" width="500">
  <br>
  <em>Clockwise from top: Alan Turing, Ada Lovelace, Edsger W. Dijkstra, Grace Hopper, and Linus Torvalds.</em>
</p>

## Description

**Codexion** is a multithreaded C concurrency simulation inspired by Edsger Dijkstra's classic Dining Philosophers problem, adapted to a collaborative software engineering setting.

`N` coders sit around a circular workstation table, with `N` shared USB dongles placed between adjacent coders. To compile, a coder must hold **both** adjacent dongles (left and right) at the same time. Each coder cycles through four states: **acquiring dongles**, **compiling**, **debugging** and **refactoring**.

The simulation ends when either:

* every coder has compiled at least `number_of_compiles_required` times (success), or
* a coder fails to start a compilation within `time_to_burnout` milliseconds of the start of their previous compilation (or of the simulation, for the first one) and **burns out**.

The goal is a deterministic, race-free and deadlock-free multithreaded runtime, written in C under the 42 Norm. Each coder is a thread, and a separate monitor thread watches for burnout.

### Key features

* **Per-dongle priority queues:** each dongle owns a binary min-heap that supports two scheduling policies:
  * **FIFO**: requests are served in ticket (arrival) order.
  * **EDF** (Earliest Deadline First): requests are ordered by `last_compile_start + time_to_burnout`, with the ticket as a deterministic tie-breaker.
* **Dual-queue upfront reservation:** a coder registers its priority in *both* adjacent dongle queues before blocking, which prevents priority inversions across shared neighbor dongles.
* **Cooldown enforcement and precise timing:** millisecond timestamps from `gettimeofday` (wall clock, `CLOCK_REALTIME`), a deadline-based `precise_sleep` that polls in sub-millisecond slices and stops early when the simulation ends, and `pthread_cond_timedwait` for exact post-release dongle cooldowns without busy-waiting. Because `pthread_cond_timedwait` also uses `CLOCK_REALTIME` by default, the absolute deadlines it receives are on the same clock as all other timestamps.
* **Clean shutdown:** every thread is joined and all memory is freed on both exit paths (burnout or quota reached).

---

## Instructions

### Prerequisites

* A POSIX-compliant operating system (Linux or macOS)
* `cc` (`gcc` or `clang`) with POSIX threads support (`-pthread`)
* GNU `make`

### Compilation

Clone the repository and build the `codexion` binary from the project root:

```bash
make
```

| Target | Effect |
| --- | --- |
| `make` / `make all` | Builds `codexion` with `-Wall -Wextra -Werror -pthread` (no unnecessary relinking). |
| `make clean` | Removes the object files (`.o`). |
| `make fclean` | Removes the object files and the `codexion` binary. |
| `make re` | Full rebuild (`fclean` followed by `all`). |

### Execution

The program takes 8 mandatory positional arguments:

```bash
./codexion <number_of_coders> <time_to_burnout> <time_to_compile> <time_to_debug> \
           <time_to_refactor> <number_of_compiles_required> <dongle_cooldown> <scheduler>
```

| Argument | Constraint | Description |
| --- | --- | --- |
| `number_of_coders` | integer ≥ 1 | Number of coders, and also of dongles. |
| `time_to_burnout` | integer ≥ 0 (ms) | Maximum time between the start of a coder's last compilation (or the start of the simulation) and the start of the next one. |
| `time_to_compile` | integer ≥ 0 (ms) | How long a coder holds two dongles while compiling. |
| `time_to_debug` | integer ≥ 0 (ms) | How long a coder spends debugging after releasing both dongles. |
| `time_to_refactor` | integer ≥ 0 (ms) | How long a coder spends refactoring before requesting dongles again. |
| `number_of_compiles_required` | integer ≥ 1 | The simulation succeeds once every coder has compiled at least this many times. |
| `dongle_cooldown` | integer ≥ 0 (ms) | Time a dongle stays unavailable after being released. |
| `scheduler` | `fifo` or `edf` | Arbitration policy used by each dongle's queue. |

Invalid input (negative numbers, non-integers, a wrong argument count, or a scheduler other than exactly `fifo` or `edf`) is rejected.

### Output format

Every state change is printed on its own line, never interleaved with another:

```
<timestamp_ms> <coder_id> has taken a dongle
<timestamp_ms> <coder_id> is compiling
<timestamp_ms> <coder_id> is debugging
<timestamp_ms> <coder_id> is refactoring
<timestamp_ms> <coder_id> burned out
```

Timestamps are in milliseconds since the start of the simulation.

### Example runs

```bash
# 4 coders, EDF scheduling, 10 ms dongle cooldown (all compilations complete)
./codexion 4 450 100 50 50 5 10 edf

# 5 coders, tight 3-wave rotation under EDF
./codexion 5 350 100 50 50 6 0 edf

# Single coder edge case: only one dongle exists, so the coder burns out at ~200 ms
./codexion 1 200 50 50 50 3 0 fifo
```

---

## Blocking cases handled

### 1. Deadlock prevention (Coffman's conditions)

A deadlock requires four simultaneous conditions: *mutual exclusion*, *hold and wait*, *no preemption* and *circular wait*. Dongles are exclusive, non-preemptible resources that a coder needs in pairs, so the first three conditions hold by design. Codexion breaks **circular wait** with a strict global resource hierarchy:

* Each coder resolves its two adjacent dongles into `first_dongle` (lower ID) and `second_dongle` (higher ID).
* Both the queue reservation (`reserve_pair`) and the dongle acquisition (`take_dongles`) always lock `first_dongle` before `second_dongle`. No thread ever holds a higher-ID dongle while waiting for a lower-ID one, so a cycle in the wait-for graph cannot form.
* **Single-coder case (`N = 1`):** a dedicated `lone_coder` path takes the only dongle once and then waits until the monitor declares burnout. This avoids waiting forever for a second dongle that does not exist (and locking the same mutex twice).

### 2. Starvation and priority inversion prevention

* **FIFO mode:** each dongle hands out a monotonically increasing `ticket` on reservation, so requests are served in strict arrival order and the wait is bounded.
* **EDF mode:** each dongle orders its waiting coders in a binary min-heap keyed by `last_compile_start + time_to_burnout`, with `ticket` as the deterministic tie-breaker.
* **Dual-queue upfront registration:** before blocking on `first_dongle`, a coder locks both dongles in ID order and inserts its request into **both** heaps. A coder can claim a dongle only when it is at the root of that dongle's heap (`heap_peek`). This stops a less urgent neighbor from grabbing an uncontested `second_dongle` ahead of a coder with an earlier deadline.

### 3. Dongle cooldown handling

When a coder releases a dongle (`dongle_release`), the dongle records `available_at = get_time_ms() + dongle_cooldown` and signals its condition variable. A waiting coder at the root of the heap converts `available_at` into an absolute `struct timespec` and sleeps in `pthread_cond_timedwait`. There is no busy-wait, and the coder wakes exactly when the cooldown expires, or immediately if the simulation stops.

### 4. Precise burnout detection and clean teardown

* A dedicated monitor thread polls every coder's `last_compile_start` at 500 µs intervals.
* Burnout is detected typically within ~1 ms of the deadline, well inside the 10 ms tolerance of the subject.
* As soon as a burnout or the global compile quota is detected, the monitor sets `stop = 1` and broadcasts on every dongle's condition variable (`wake_all_dongles`). Every blocked thread wakes up and exits, so all threads can be joined cleanly.
* Timing uses the wall clock, as the subject permits. A system clock adjustment (e.g. NTP step) during a run could skew timestamps, which is an accepted trade-off against `CLOCK_MONOTONIC`.

### 5. Log serialization and post-burnout cutoff

All output goes through a single `log_event` function protected by `log_mutex`. Inside the critical section, `is_stopped(sim)` is checked **before** writing to `stdout`:

* Concurrent threads can never interleave partial lines.
* When a burnout is logged (`is_burnout = 1`), `stop` is set in the same lock sequence, so no status line can ever be printed after `<timestamp> <id> burned out`.

---

## Thread synchronization mechanisms

### Primitives used

| Primitive | Scope | Purpose |
| --- | --- | --- |
| `pthread_mutex_t dongle->mutex` | one per dongle (`N`) | Protects `holder`, `available_at`, `next_ticket` and the dongle's heap. |
| `pthread_cond_t dongle->cond` | one per dongle (`N`) | Notifies waiting coders of a state change: dongle released, cooldown elapsed, or simulation stopped. |
| `pthread_mutex_t coder->state_mutex` | one per coder (`N`) | Synchronizes reads and writes of `last_compile_start` and `compile_count` between a coder and the monitor. |
| `pthread_mutex_t sim->stop_mutex` | global (1) | Guards the termination flag `sim->stop`. |
| `pthread_mutex_t sim->log_mutex` | global (1) | Serializes timestamped output and enforces the post-burnout cutoff. |
| `t_heap` (custom min-heap) | one per dongle (`N`) | Priority queue of `{coder_id, priority_key, ticket}` entries with `O(log N)` insertion and removal and `O(1)` root inspection. Protected by its dongle's mutex. |

### Preventing race conditions and coordinating coders with the monitor

1. **Burnout timer vs. compile quota (`coder->state_mutex`)**
   * When a coder starts compiling, `reset_compile_timer` locks `coder->state_mutex` and sets `last_compile_start = get_time_ms()` **before** logging `is compiling`.
   * Only after `precise_sleep(sim, time_to_compile)` finishes does `increment_compile_count` lock the same mutex to do `compile_count++`.
   * This prevents the monitor from seeing `compile_count == required_compiles` and stopping the simulation before the coder's final `is compiling` line has been logged.

2. **Condition-variable wait predicate (`dongle->mutex` + `dongle->cond`)**
   * A waiting coder evaluates `dongle_ready(coder, dongle)` inside `while (!is_stopped(sim) && !dongle_ready(coder, dongle))` while holding `dongle->mutex`.
   * `dongle_ready` is true if and only if `dongle->holder == -1`, the caller is at the root of `dongle->queue`, and `get_time_ms() >= dongle->available_at`.
   * Re-checking the predicate in a loop makes spurious wakeups harmless, and it guarantees mutual exclusion on ownership transfer.

3. **Monitor broadcast shutdown (`stop_mutex` + `wake_all_dongles`)**
   * When the monitor detects `get_time_ms() - last_compile_start >= time_to_burnout` or `all_coders_done(sim)`, it calls `request_stop(sim)` to set `sim->stop = 1`, then locks each `dongle->mutex` in turn and calls `pthread_cond_broadcast(&dongle->cond)`.
   * Taking `dongle->mutex` around the broadcast prevents the classic *lost wakeup*: a coder cannot check `is_stopped(sim) == 0` and then miss the broadcast just before entering `pthread_cond_wait`.

---

## Resources

### Classic references and documentation

* **Edsger W. Dijkstra (1971):** *Hierarchical Ordering of Sequential Processes*. Original formulation of the Dining Philosophers problem and of resource-hierarchy deadlock prevention.
* **E. G. Coffman, M. J. Elphick, A. Shoshani (1971):** *System Deadlocks*, ACM Computing Surveys. Formal characterization of the four necessary conditions for deadlock.
* **C. L. Liu, James W. Layland (1973):** *Scheduling Algorithms for Multiprogramming in a Hard-Real-Time Environment*, JACM. Theoretical foundation of Earliest Deadline First scheduling.
* **POSIX threads and Linux manual pages:** `pthreads(7)`, `pthread_mutex_lock(3p)`, `pthread_cond_wait(3p)`, `pthread_cond_timedwait(3p)`, `gettimeofday(2)`.
* **Valgrind documentation:** *Memcheck* (leaks and invalid accesses) and *Helgrind* (data races and lock-order violations).

### Use of AI

AI assistance (Gemini) was used as a technical thought partner and code-review aid, for the following tasks:

* **Concurrency and architecture review:** analyzing the lock-ordering invariants across `first_dongle` and `second_dongle`, identifying the dual-queue reservation (`reserve_pair`) that removes EDF priority inversions on odd-sized rings, and resolving a race between `compile_count` updates and `log_status`.
* **Verification and stress-testing tooling:** designing the Python verification scripts (`verify_edge_cases.py`, `stress_test.py`) and a C fault-injection harness (`tests/fault_inject.c`) that sweeps simulated `malloc` and `pthread_create` failures under Valgrind Memcheck and Helgrind.
* **Documentation:** structuring and refining the technical explanations in this `README.md`.

All core C sources (`src/*.c`), headers (`includes/*.h`), data structures and `Makefile` rules were written, debugged and verified manually, in compliance with the 42 Norm.

## Resources

* **Youtube playlist:** [Unix Threads in c](https://youtube.com/playlist?list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2&si=jH-KGQgo6LaVE47P)
* **DEV Community article:** [Understanding Threads in Computing: A Practical Guide for Developers](https://dev.to/farhadrahimiklie/understanding-threads-in-computing-a-practical-guide-for-developers-20c2)
