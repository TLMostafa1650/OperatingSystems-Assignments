# System Information Snapshot — sysinfo

**Student:** Mostafa El Hosseny Mostafa
**ID:** 23011539
**Course:** Operating Systems

## What This Program Does

This program collects system information by spawning **4 child processes**,
each running a different command.
The parent assembles the final output by waiting for each child sequentially using `waitpid()`.

## Commands Used

1. **KERNEL VERSION** — `uname -a` — shows OS name and kernel version
2. **SYSTEM UPTIME** — `uptime` — shows how long the system has been running
3. **DISK USAGE** — `df -h` — shows disk partitions and free space
4. **MEMORY USAGE** — `free -h` — shows RAM and swap usage

## Key System Calls Used

- `fork()` — creates a child process
- `execvp()` — replaces child with a system command
- `waitpid()` — parent waits for each child before continuing
- `exit()` — called by child if `execvp` fails
