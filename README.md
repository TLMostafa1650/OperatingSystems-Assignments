# 🖥️ Operating Systems Assignments
**Alexandria University — Faculty of Computers and Data Science**
**Course:** Operating Systems | **Semester:** Spring 2026

---

## 📌 Assignments Overview


### Assignment 1 — Process & Shell Automation

**Concepts:** Process creation, `fork()`, `exec()`, Bash scripting, file I/O

A C program that spawns a child process using `fork()` and uses `exec()` to execute a Bash script. The script creates a personalized directory structure with student information and system data.

**Programs:**
| File | Description |
|------|-------------|
| `simple_shell_23011539.c` | C program that forks a child and executes the Bash script |
| `task_23011539.sh` | Bash script that creates the directory and output files |

**Script arguments:**
```
./simple_shell_23011539 "Mostafa El Hosseny Mostafa" 23011539
```

**Generated directory structure:**
```
assignment_23011539/
    info_23011539.txt       # Student name, ID, course
    system_23011539.txt     # Current user, date, directory, running processes
    message_23011539.txt    # Personalized message with name and ID
```

**How to build and run:**
```bash
gcc -Wall -Wextra -o simple_shell_23011539 simple_shell_23011539.c
./simple_shell_23011539 "Mostafa El Hosseny Mostafa" 23011539
```

**Key system calls used:**
- `fork()` — creates a child process
- `execvp()` / `execlp()` — replaces child process image with the Bash script
- `waitpid()` — parent waits for child to finish

---

### Assignment 2 — System Information Collector

**Concepts:** Multiple child processes, `fork()`, `execvp()`, `waitpid()`, process synchronization

A C program that spawns 4 child processes, each running a different Linux system command to collect system information. The parent assembles the labelled output after each child completes.

**Deliverables:**
| File | Description |
|------|-------------|
| `sysinfo.c` | Full source code |
| `Makefile` | Compiles with `make` |
| `README.md` | Brief explanation of the work |

**Commands run by child processes:**
| Child | Command | Label |
|-------|---------|-------|
| 1 | `uname -a` | `=== KERNEL VERSION ===` |
| 2 | `uptime` | `=== SYSTEM UPTIME ===` |
| 3 | `df -h` | `=== DISK USAGE ===` |
| 4 | `free -h` | `=== MEMORY USAGE ===` |

**How to build and run:**
```bash
cd Assignment2
make
./sysinfo
```

**Key system calls used:**
- `fork()` — spawns each child process
- `execvp()` — replaces child with the system command
- `waitpid()` — parent waits for each child before proceeding
- `exit()` — called by child if `exec*()` fails

---


### Assignment 3 — Inter-Process Communication via Named Pipes (FIFO)
**Concepts:** IPC, Named Pipes, process synchronization, file I/O

Two independent programs (no parent-child relationship) communicate through a Named Pipe (FIFO). The generator sends a continuous stream of structured log messages; the logger filters only `CRITICAL` events and persists them to `audit.log`.

**Programs:**
| Executable | Source | Role |
|------------|--------|------|
| `generator` | `generator.c` | Produces mixed log messages into the FIFO |
| `logger` | `logger.c` | Reads from FIFO, filters CRITICAL events, writes to `audit.log` |

**Message format:**
```
[TAG]: [TIMESTAMP] - [MESSAGE_BODY]
```
**Example output in `audit.log`:**
```
CRITICAL: 1776945948 - Kernel Panic: Null pointer dereference
CRITICAL: 1776945953 - Kernel Panic: Null pointer dereference
CRITICAL: 1776945955 - Memory utilization above 95%
```

**How to build and run:**
```bash
cd Assignment3
make

# Terminal 1
./logger

# Terminal 2
./generator
```

**Key system calls used:**
- `mkfifo()` — creates the Named Pipe
- `open()` with `O_WRONLY` / `O_RDONLY` — blocking open for synchronization
- `read()` / `write()` — real-time data transfer
- `strncmp()` — pattern matching for CRITICAL filter

---

## 🛠️ Environment

- **OS:** Ubuntu Linux
- **Language:** C (C99)
- **Compiler:** GCC
- **Shell:** Bash

---

## 👤 Author

**Mostafa El Hosseny Mostafa**
Alexandria University — Faculty of Computers and Data Science
