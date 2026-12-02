# Virtual Memory & MMU Simulator

A modular C11-based simulator of a virtual memory management system, modeling the core mechanisms involved in virtual-to-physical address translation and physical memory management.

The project focuses on low-level systems programming, explicit memory representation, bitwise operations, and hardware-inspired memory management components.

**Status:** In Development

## Project Overview

This project simulates a virtual memory subsystem, including virtual-to-physical address translation, hierarchical page tables, physical frame allocation, and memory access protection.

The system models key components of a memory translation pipeline, including a Translation Lookaside Buffer (TLB), a Memory Management Unit (MMU), and a basic Page Fault Handler.

An interactive ncurses-based terminal dashboard provides runtime visualization of memory state, translation results, TLB statistics, and simulator events. It also supports interactive mapping, unmapping, and address translation, including step-by-step visualization of the translation process.

The implementation emphasizes low-level C programming concepts such as bitwise operations, pointers, dynamic memory allocation, memory ownership, and modular system design.

## Architecture

The simulator is designed as a set of independent components with clearly defined responsibilities.

| Component | Responsibility | Status |
|---|---|---|
| Virtual Address Decoder | Decomposes virtual addresses into page directory index, page table index, and page offset. | Implemented |
| Page Table Entry (PTE) | Encodes physical frame numbers, presence status, and READ/WRITE/EXECUTE permission flags. | Implemented |
| Page Table & Page Directory | Implement a two-level hierarchical page table structure and manage page table resources. | Implemented |
| Physical Memory Manager | Manages simulated physical memory and physical frame allocation and deallocation. | Implemented |
| Page Table Manager | Coordinates page mapping and unmapping, physical frame allocation, and page table management. | Implemented |
| Translation Lookaside Buffer (TLB) | Caches recent address translations using an LRU replacement policy and tracks hits and misses. | Implemented |
| Memory Management Unit (MMU) | Coordinates address translation, TLB lookups, page table walks, permission validation, and physical address generation. | Implemented |
| Memory Access Protection | Validates READ, WRITE, and EXECUTE permissions and detects protection violations. | Implemented |
| Page Fault Handler | Handles basic page faults by allocating and mapping a new physical page. | Implemented |
| Terminal Dashboard | Provides interactive controls and visualizes memory state, translation details, TLB statistics, and simulator events. | Implemented |
| Step-by-Step Translation View | Displays the translation pipeline, including address decomposition, TLB lookup, page table walks, and permission checks. | Implemented |
| Full Demand Paging | Extends page fault handling to load page contents from simulated secondary storage. | Planned |
| Page Replacement Manager | Implements page replacement policies such as FIFO and LRU. | Planned |
| Backing Store | Simulates storage for pages that are not currently resident in physical memory. | Planned |
| Multiple Address Spaces | Supports isolated virtual address spaces with independent page tables. | Planned |
| Performance Analysis | Measures translation statistics, TLB efficiency, page fault rates, and replacement algorithm performance. | Planned |


## Future Improvements

- **Full Demand Paging** – Extend page fault handling to support loading page contents from simulated secondary storage.
- **Backing Store** – Implement simulated storage for pages that are not currently resident in physical memory.
- **Page Replacement Algorithms** – Add FIFO and LRU page replacement policies for managing physical memory under allocation pressure.
- **Multiple Address Spaces** – Support isolated virtual address spaces with independent page tables.
- **Performance Analysis** – Add translation statistics, TLB efficiency measurements, page fault rates, and page replacement comparisons.
- **Extended Memory Inspection** – Add more interactive memory inspection and data access capabilities through the terminal interface.

## Build & Test

### Prerequisites

- GCC with C11 support
- GNU Make
- Git
- ncurses development library (wide-character support)
- pkg-config

On Ubuntu/Debian, install the required dependencies:

```bash
sudo apt install build-essential git libncurses-dev pkg-config
```

### Clone the Repository

Clone the repository with its Unity submodule:

```bash
git clone --recurse-submodules https://github.com/chenmug/virtual-memory-simulator.git
cd virtual-memory-simulator
```

### Build and Run

Build the simulator:

```bash
make simulator
```

Build and launch the terminal dashboard:

```bash
make run
```

### Run Tests

Run all unit tests:

```bash
make test
```

Run all tests with AddressSanitizer and UndefinedBehaviorSanitizer:

```bash
make sanitize
```

Remove generated build files:

```bash
make clean
```

## Technical Stack

- **Language:** C11
- **Platform:** Linux
- **Build System:** GNU Make
- **Terminal UI:** ncurses
- **Testing:** Unity
- **Debugging:** GDB
- **Memory Analysis:** AddressSanitizer and UndefinedBehaviorSanitizer

## Design Principles

- **Modular Architecture** – Independent components with well-defined interfaces and responsibilities.
- **Explicit Memory Representation** – Direct control over memory structures and bit-level data encoding.
- **Memory Ownership** – Clear allocation, deallocation, and ownership responsibilities.
- **Separation of Concerns** – Distinct responsibilities for memory management, address translation, and user interface components.
- **UI/Core Separation** – Keeping the terminal interface independent from the core memory management logic.
- **Resource Safety** – Handling allocation failures and ensuring resources are properly released.
- **Testability** – Designing components with clear interfaces and independently testable behavior.

## Project Scope

This project is a standalone software simulation of a virtual memory management subsystem.

It models virtual address translation and physical memory using data structures allocated within a regular user-space process. It does not modify the host operating system's page tables or directly interact with physical hardware.

The simulator currently uses:

- **Virtual Address Space:** 32-bit addresses.
- **Page Size:** 4KB.
- **Page Table Structure:** Two-level paging, with 10 bits for each page table index and 12 bits for the page offset.
- **Physical Memory:** 1MB, divided into 256 frames of 4KB each.
- **TLB Capacity:** 16 entries, using LRU replacement.

## Learning Objectives

This project provides hands-on experience with:

- Low-level systems programming using C11.
- Computer architecture and MMU fundamentals.
- Virtual memory and address translation mechanisms.
- Bitwise operations and binary data representation.
- Pointers, dynamic memory allocation, and memory ownership.
- Data structure design and implementation.
- Operating system memory management concepts.
- Modular software architecture and system-level debugging.
- Terminal-based system visualization using ncurses.

---

*Developed as an independent systems programming project.*