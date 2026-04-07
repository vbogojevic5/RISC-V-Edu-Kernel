# RISC-V educational kernel (OS course project)

A small **multithreaded**, **time-sliced** kernel for **64-bit RISC-V (RV64IMA)**, written in **C++** with **assembly** for traps and context switching. User code and the kernel are **statically linked** into a single image and run under **QEMU** (`virt` machine), similar to typical embedded course setups.

Kernel responsibilities in this repo include: heap allocation, threads, semaphores, cooperative + preemptive scheduling (timer), and a buffered console (UART).

## Prerequisites

- **RISC-V GCC toolchain** (e.g. `riscv64-unknown-elf-gcc` / `riscv64-linux-gnu-gcc`) on your `PATH`
- **QEMU** for RISC-V: `qemu-system-riscv64`
- **GNU Make** and a Unix-style environment (Linux, WSL, or the course VM). The `Makefile` uses GNU `find` features.

## Build

From the project root:

```sh
make
```

Produces the `kernel` ELF binary and a disassembly listing `kernel.asm`.

Clean build artifacts:

```sh
make clean
```

## Run

Run the kernel in QEMU (no graphical console; serial I/O in the terminal):

```sh
make qemu
```

Stop QEMU with `Ctrl+A`, then `X`, or your IDE’s stop button.

Debug with QEMU waiting for GDB (see the hint printed by Make for the port):

```sh
make qemu-gdb
```

Then attach with GDB / `gdb-multiarch` using `target remote` as instructed.

## Where to put code

| Location | Role |
|----------|------|
| `src/` | Kernel sources (`.cpp`, `.S`) and **entry** / **`userMain.cpp`** — your application entry is `void userMain();`, started by the kernel bootstrap in `main.cpp`. |
| `h/` | Your project headers (`syscall_c.hpp`, `syscall_cpp.hpp`, internal kernel headers, etc.). |
| `lib/` | Prebuilt **static libraries** (`hw.lib`, `mem.lib`, `console.lib`) and C headers (`hw.h`, …) supplied with the base project. |
| `test/` | Optional extra tests / demos (compiled into the same kernel if present). |

The linker script is `kernel.ld`. Do not remove required libraries from `Makefile` unless you know you are replacing that functionality.

---

## System interface overview

User code should talk to the OS through the **C** and **C++** APIs below. **ABI numbers** are what the trap handler uses (`a0` = syscall id); you normally only call the C/C++ wrappers.

### C API (`h/syscall_c.hpp`)

| Syscall ID | Function | Purpose |
|------------|----------|---------|
| `0x01` | `void* mem_alloc(size_t size)` | Allocate memory from the kernel heap. |
| `0x02` | `int mem_free(void* p)` | Free memory allocated with `mem_alloc`. |
| `0x11` | `int thread_create(thread_t* handle, void (*start_routine)(void*), void* arg)` | Create a thread; stack is allocated inside the wrapper. |
| `0x12` | `int thread_exit()` | Terminate the current thread. |
| `0x13` | `void thread_dispatch()` | Yield CPU to another thread (scheduler). |
| `0x14` | `void thread_join(thread_t handle)` | Wait until the given thread finishes (extension vs. minimal specs). |
| `0x21` | `int sem_open(sem_t* handle, unsigned init)` | Create a semaphore. |
| `0x22` | `int sem_close(sem_t handle)` | Destroy a semaphore. |
| `0x23` | `int sem_wait(sem_t id)` | Down / wait. |
| `0x24` | `int sem_signal(sem_t id)` | Up / signal. |
| `0x31` | `int time_sleep(time_t)` | Sleep for a number of timer ticks. |
| `0x41` | `char getc()` | Read a character from the console (may block). |
| `0x42` | `void putc(char c)` | Write a character to the console. |

Types: `thread_t` is an opaque thread handle (`typedef` to the internal `TCB*`). `sem_t` is an opaque semaphore handle (`typedef` to `Sem*`). **`TCB` / `Sem` are kernel types** — use the handles and the API above from application logic.

### C++ API (`h/syscall_cpp.hpp`)

| Class / feature | Methods / notes |
|-----------------|-----------------|
| Global `new` / `delete` | Routed to `mem_alloc` / `mem_free`. |
| `Thread` | Constructor `(void (*)(void*), void*)`, `start()`, `join()`, `dispatch()`, `sleep(time_t)`, optional override `run()` when using the default constructor. |
| `Semaphore` | `wait()`, `signal()`, destructor closes the semaphore. |
| `PeriodicThread` | Derive and implement `periodicActivation()`; uses sleep in a loop. |
| `Console` | `getc()`, `putc(char)` — wrappers around the C calls. |

---

## License

See `LICENSE` in the repository.
