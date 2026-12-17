# Leakachu ⚡
### Gotta catch every leak!

Leakachu is a lightweight memory allocation tracking library written in C11 for Linux. It helps developers understand how their applications use dynamically allocated memory and identify allocations that were never freed.

I built this project to explore how dynamic memory allocation works internally, how allocation metadata can be maintained, and how memory leaks can be tracked using C.

The idea is simple: keep track of every allocation, monitor memory usage, and report what the application forgot to free.

## What does it do?

Leakachu provides a small API that wraps standard heap allocation functions.

- Tracks allocations made through `ms_malloc()` and `ms_calloc()`.
- Keeps track of resized allocations through `ms_realloc()`.
- Records deallocation through `ms_free()`.
- Monitors current and peak memory usage.
- Maintains allocation and deallocation statistics.
- Reports allocations that remain unfreed.
- Identifies invalid and repeated frees of tracked pointers.

## How does it work?

Whenever an application requests memory through Leakachu, the library allocates the requested memory and creates a separate metadata record.

Each record stores the allocated address, allocation size and allocation status.

These records are currently maintained using a linked list.

When memory is freed, Leakachu updates its internal statistics and marks the corresponding allocation as inactive.

At the end of execution, the reporting function traverses the allocation records and identifies any allocations that are still active.

This approach keeps the implementation relatively simple and makes it a useful starting point for experimenting with memory management and debugging techniques.

## Example

```c
#include "memscope.h"

int main(void)
{
    char *buffer = ms_malloc(128);

    if (buffer == NULL)
        return 1;

    /* Use allocated memory */

    ms_report();

    ms_free(buffer);

    ms_shutdown();

    return 0;
}
```

If an allocation is not freed, Leakachu reports its address and size.

Example output:

```text
========== MemScope Report ==========

Active allocations : 1
Total allocations  : 2
Total frees        : 1
Current memory     : 80 bytes
Peak memory        : 208 bytes
Total allocated    : 248 bytes

---------- Memory Leaks ----------

LEAK: Address=0x... | Size=80 bytes

=====================================
```

## Project Structure

```text
leakachu/
├── include/
│   └── memscope.h
├── src/
│   └── memscope.c
├── examples/
│   └── demo.c
├── tests/
│   └── test_memscope.c
├── CMakeLists.txt
└── README.md
```

## Building

Leakachu currently targets Linux and uses C11.

### Requirements

- GCC or another C11-compatible compiler
- CMake 3.16+
- GNU Make

### Compile

```bash
git clone https://github.com/dewangbhanushali-25/leakachu.git

cd leakachu

cmake -S . -B build

cmake --build build -j$(nproc)
```

### Run the example

```bash
./build/memscope_demo
```

### Run tests

```bash
ctest --test-dir build --output-on-failure
```

## Current Implementation

| Component | Implementation |
|---|---|
| Language | C11 |
| Allocation tracking | Linked list |
| Memory allocation | Standard C heap allocator |
| Build system | CMake |
| Testing | CTest |
| Platform | Linux |

## Current Limitations

Leakachu is an experimental project and is still under development.

- It tracks only allocations made through its own API.
- Allocation lookup currently uses a linked list.
- The current implementation is not thread-safe.
- Allocation source locations are not tracked yet.
- It does not replace full-featured memory debugging tools such as Valgrind or AddressSanitizer.

## What's Next?

There are several things I want to explore as the project develops:

- Replace linked-list lookup with a hash table.
- Track allocation source files and line numbers.
- Add thread-safe allocation tracking.
- Measure the overhead introduced by tracking.
- Explore memory fragmentation statistics.
- Improve the reporting interface.

## Why I built this

I wanted to get a better understanding of what happens behind `malloc()` and `free()`, rather than treating dynamic memory allocation as a black box.

Building Leakachu has been a practical way to work with pointers, linked lists, memory bookkeeping, C APIs, debugging and build systems.

There is still a lot to improve, and that's part of the project.

---

**Built with C, curiosity, and a few memory leaks. ⚡**

