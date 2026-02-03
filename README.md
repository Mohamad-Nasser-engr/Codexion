# *This project has been created as part of the 42 curriculum by [monasser](https://profile-v3.intra.42.fr/users/monasser).*

# Description

**Codexion** is a high-performance multithreading project that simulates resource contention among multiple coders (threads). It is a modified take on the "Dining Philosophers" problem, introducing advanced scheduling policies like **FIFO** and **EDF** to prevent "burnout" (starvation).

## 🚀 Overview

In this simulation, coders compete for a limited number of USB dongles. A coder requires **two dongles** (left and right) to compile. If a coder fails to compile within a specific timeframe (`t_burn`), they burn out and the simulation ends.



### Key Features
* **Thread Synchronization:** Uses threads and mutexes for safe concurrent execution.
* **Custom Schedulers:** Choose between First-In-First-Out (FIFO) or Earliest Deadline First (EDF) logic.
* **Monitoring System:** Independent "burn" threads monitor each coder's status in real-time.
* **Cooldown Mechanism:** Mutexes have a mandatory cooldown period after release, increasing the difficulty of resource management.

---

## 🛠️ Usage

### Compilation
The project uses a `Makefile` with standard flags (`-Wall -Wextra -Werror -pthread`).

```bash
make all      # Build the codexion executable
make clean    # Remove object files
make fclean   # Remove objects and executable
make re       # Rebuild project
```

### Execution
```bash
./codexion [num_coders] [t_burn] [t_comp] [t_debug] [t_refac] [req_compiles] [d_cool] [scheduler]
```
### Argument Description
```
num_coders: Number of coders and dongles.
t_burn: Time (ms) before a coder burns out.
t_comp: Time (ms) required to compile.
t_debug: Time (ms) spent debugging after compilation.
t_refac: Time (ms) spent refactoring.
req_compiles: Number of successful compiles required to finish.
d_cool: Time (ms) a dongle remains "unready" after use.
scheduler: fifo or edf.
```
### Execution Example:
```
./codexion 10 250 10 20 10 10 10 fifo
```


### Blocking Cases Handled
This implementation specifically addresses the following concurrency challenges to ensure a stable and fair simulation:

1. Deadlock Prevention (Coffman’s Conditions)
To prevent deadlocks, we break the Circular Wait condition. We use an Asymmetric Resource Acquisition strategy:

	Coder 1: Picks up the Left dongle first, then the Right.

	All other Coders: Pick up the Right dongle first, then the Left. By forcing one coder to reverse their locking order, we ensure that a cycle of dependencies can never form.

2. Starvation Prevention
The centralized Scheduler prevents specific threads from being perpetually "skipped" over:

	FIFO: Ensures strict chronological order of access.

	EDF: Prioritizes threads closest to their burnout deadline, dynamically preventing starvation for threads in critical state.

3. Cooldown Handling
USB dongles have a d_cool period. We handle this using a ready flag within a specialized mutex structure (t_mutex_cooldown). A thread may pass the scheduler but will still block on a condition variable until the previous user’s cooldown period has expired.

4. Precise Burnout Detection
We avoid "lazy" monitoring. Instead of a single loop checking all threads, each coder has a dedicated Burn Thread using pthread_cond_timedwait. This allows for millisecond-precise detection the exact moment a deadline passes, rather than waiting for a monitor's polling cycle.

5. Log Serialization
To prevent "garbled" text (interleaved output from multiple threads), all printf calls are protected by a shared burn_mutex. This ensures that a log message (e.g., "taken a dongle") is printed atomically.

### Thread Synchronization Mechanisms
Our solution coordinates access to shared resources (dongles, logging, and the monitor) using standard POSIX primitives and custom logic.

1. pthread_mutex_t
Dongles: Each dongle is a mutex ensuring only one coder uses it at a time.

	State Protection: The burn_mutex protects the shared "burn" status and "completed" counts, preventing race conditions where multiple threads might try to end the simulation simultaneously.

2. pthread_cond_t
The Scheduler Gate: Used in wait_scheduler to put threads to sleep while they wait for their turn in the FIFO/EDF queue.

	Cooldown Sync: Used to signal waiting threads the moment a dongle becomes ready after its cooldown period.

3. Custom Event Implementation
We implemented a Centralized Traffic Controller pattern.

	Registration: Threads "register" their intent in a waiting array.

	Coordination: When a thread finishes compiling, it calls pthread_cond_broadcast. All waiting threads wake up and re-evaluate the scheduling logic (is_edf_priority or is_fifo_head) to see who proceeds next.

### Resources
[Code Vault: Short introduction to threads](https://www.youtube.com/watch?v=d9s_d28yJq0&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)

#### **AI USAGE:**
AI was used to:
1. Write this README
2. Fix norminette issues
