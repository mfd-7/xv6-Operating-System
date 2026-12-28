# xv6-riscv Operating System (C)

Custom kernel extensions, system calls and scheduling implementations built in C on [MIT xv6-RISCV](https://github.com/mit-pdos/xv6-riscv/tree/fa2ddcb7ca87a77af579380a6eafd5aff163b44f) (`fa2ddcb7`) for CSE321 Operating Systems coursework.

Only the patch files and modified or added kernel/user sources are tracked here so upstream MIT xv6 boilerplate stays out of the repo.

## Structure

```text
xv6-Operating-System/
├── Project/
│   ├── Project_Sec_15_Group_10.patch   # Process monitoring patch for upstream xv6
│   └── src/                            # Modified kernel files and new user programs
└── Assignment/
    ├── lottery.patch                   # Lottery scheduler patch for upstream xv6
    └── src/                            # Modified kernel files and scheduler test program
```

## 1. Project — Process Monitoring System Calls

Group project (`CSE321 Section 15, Group 10`) adding process inspection and monitoring system calls along with user-space utilities and a test workload.

| System Call | Number | User Command | Description |
| :--- | :--- | :--- | :--- |
| `SYS_ps` | 23 | `ps` | Prints active process table info via `procdump` |
| `SYS_sleep` | 24 | `sleep N` | Timed pause wrapper for user workloads |
| `SYS_psinfo` | 25 | `psinfo PID` | Displays name, state and user address-space size for a given PID |
| `SYS_psfilter` | 26 | `psfilter STATE` | Lists and counts processes matching a state (`1` USED, `2` SLEEPING, `3` RUNNABLE, `4` RUNNING, `5` ZOMBIE) |
| `SYS_pscount` | 27 | `pscount` | Counts all allocated process slots including zombies |
| `SYS_psstat` | 28 | `psstat` | Reports process table capacity, allocated count and per-state breakdown |

Additional test utility: `pstest N` spawns `1` to `5` sleeping child processes so state filters and counts can be exercised inside QEMU.

## 2. Assignment — Lottery Scheduler

Proportional-share CPU scheduler replacing the default round-robin selection loop in `kernel/proc.c` with ticket-based lottery scheduling (single CPU default in `Makefile`).

| System Call | Number | User Command | Description |
| :--- | :--- | :--- | :--- |
| `SYS_settickets` | 23 | `test_scheduler TICKETS` | Assigns scheduling tickets to a process and runs a CPU-bound loop to observe proportional execution |

## How to Apply and Run

Requires Linux or Ubuntu on WSL with GNU Make, GCC RISC-V toolchain (`gcc-riscv64-linux-gnu`), Perl and QEMU (`qemu-system-riscv64`).

```bash
git clone https://github.com/mit-pdos/xv6-riscv.git
cd xv6-riscv
git checkout fa2ddcb7ca87a77af579380a6eafd5aff163b44f

# Apply the Process Monitoring project patch
git apply /path/to/Project/Project_Sec_15_Group_10.patch

# OR on a clean checkout, apply the Lottery Scheduler assignment patch
git apply /path/to/Assignment/lottery.patch

make clean && make qemu
```

Press `Ctrl+A`, release and press `X` to exit QEMU.

## Credits

Base operating system kernel: [MIT PDOS xv6-riscv](https://github.com/mit-pdos/xv6-riscv) (commit `fa2ddcb7`).
