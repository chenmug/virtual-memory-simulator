# Virtual Memory & MMU Simulator

A modular C11-based simulator of a virtual memory management system, modeling the core mechanisms involved in virtual-to-physical address translation, physical memory management, and memory access handling.

The project focuses on low-level systems programming, explicit memory representation, bitwise operations, and hardware-inspired memory management components.

**Status:** In Development

Current Progress: Physical Memory Manager, Virtual Address Decoder, and Page Table Entry modules implemented, each with an independent unit test suite.

## Project Overview

This project aims to simulate a virtual memory subsystem, including the translation of virtual addresses into physical addresses and the management of simulated physical memory.

The simulator models the main stages of a virtual memory translation pipeline, including hierarchical page tables, Translation Lookaside Buffer (TLB) caching, page fault handling, physical frame allocation, and page replacement algorithms.

The implementation emphasizes understanding and applying low-level programming concepts in C, including bit-level data representation, pointers, dynamic memory allocation, memory ownership, and modular system design.

## Features & Development Status

### Implemented Features

- **Physical Memory Management** – Simulated physical memory with frame allocation, deallocation, and bitmap-based frame tracking.
- **Controlled Memory Access** – Access to allocated physical frames using frame indices and offsets.
- **Virtual Address Decomposition** – Splitting 32-bit virtual addresses into page directory index, page table index, and page offset.
- **Page Table Entry Encoding** – 32-bit PTE representation with explicit bit-level encoding of physical frame numbers, presence status, and read/write/execute permissions.
- **PTE Validation and Inspection** – Validation of frame numbers and flags, with operations for checking permissions, presence, and extracting physical frame numbers.
- **Unit Testing** – Independent unit test suites implemented using the Unity testing framework.
- **Runtime Safety Checks** – Support for AddressSanitizer and UndefinedBehaviorSanitizer.

### Planned Features

- **Hierarchical Page Tables** – Multi-level page table structures for mapping virtual pages to physical frames.
- **Address Translation** – Virtual-to-physical address translation using hierarchical page tables.
- **Translation Lookaside Buffer (TLB)** – Translation cache with hit/miss tracking and configurable replacement policies.
- **Page Fault Handling** – Demand paging and simulated loading of non-resident pages.
- **Memory Protection** – Read, write, and execute permission checks.
- **Multiple Address Spaces** – Isolated virtual address spaces with independent page tables.
- **Page Replacement Algorithms** – FIFO and LRU page replacement policies.
- **Backing Store** – Simulated storage for pages that are not currently resident in physical memory.
- **Performance Analysis** – Translation statistics, TLB efficiency, page fault rates, and replacement algorithm comparisons.
- **Interactive Terminal Interface** – Runtime monitoring, memory inspection, and step-by-step execution.

## Architecture

The simulator is designed as a set of independent components with clearly defined responsibilities.

| Component | Responsibility | Status |
|---|---|---|
| Virtual Address Decoder | Decomposes virtual addresses into page directory index, page table index, and page offset. | Implemented |
| Page Table Entry | Encodes physical frame numbers, presence status, and access permission flags in a 32-bit entry. | Implemented |
| Page Table Manager | Creates, manages, and traverses hierarchical page tables. | Planned |
| Address Translation Engine | Coordinates virtual-to-physical address translation. | Planned |
| Physical Memory Manager | Manages simulated physical memory and physical frame allocation. | Implemented |
| TLB | Caches recent virtual-to-physical address translations. | Planned |
| Page Fault Handler | Handles non-resident pages, demand paging, and page loading operations. | Planned |
| Memory Access Validation | Validates access permissions and detects protection violations. | Planned |
| Page Replacement Manager | Implements page replacement policies such as FIFO and LRU. | Planned |
| Backing Store | Simulates storage for non-resident pages. | Planned |
| Terminal Interface | Provides runtime visualization, memory inspection, and interaction with the simulator. | Planned |

## Build & Test

### Prerequisites

- GCC with C11 support
- GNU Make
- Git

### Clone the Repository

Clone the repository with its Unity submodule:

```bash
git clone --recurse-submodules https://github.com/chenmug/virtual-memory-simulator.git
cd virtual-memory-simulator
```

### Build and Run Tests

Unit tests are implemented using the Unity testing framework. Each module has an independent test executable, and all test suites can be built and executed through a single Make command.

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
- **Debugging:** GDB
- **Testing:** Unity testing framework
- **Memory Analysis:** AddressSanitizer, UndefinedBehaviorSanitizer, and Valgrind

## Design Principles

- **Modular Architecture** – Independent components with well-defined interfaces and responsibilities.
- **Explicit Memory Representation** – Direct control over memory structures and bit-level data encoding.
- **Memory Ownership** – Clear allocation, deallocation, and ownership responsibilities.
- **Separation of Concerns** – Independent simulation logic and terminal interface.
- **Deterministic Execution** – Reproducible workloads and predictable simulation behavior.
- **Memory Consistency** – Maintaining consistency between page tables, TLB entries, and physical frame allocation state.
- **Invariant Validation** – Enforcing memory management invariants and detecting invalid mappings or inconsistent internal states.
- **Observability** – Structured runtime visualization, memory inspection, and detailed event tracing.

## Project Scope

This is a standalone software simulation of a virtual memory management subsystem.

The simulator models virtual address translation, hierarchical page tables, and physical memory using data structures allocated within a regular user-space process. It does not modify the host operating system's page tables or directly interact with physical hardware.

The initial implementation uses:

- A 32-bit virtual address model.
- 4KB pages.
- A two-level page table structure, with 10 bits for each page table index and 12 bits for the page offset.
- 1MB of simulated physical memory, divided into 256 frames of 4KB each.

The initial architecture provides a foundation for future extensions and additional memory configurations.

## Development Roadmap

1. **Physical Memory Manager** – Implemented.
2. **Virtual Address Decomposition** – Implemented.
3. **Page Table Entry Encoding** – Implemented.
4. Hierarchical Page Tables and Page Table Manager.
5. Address Translation and TLB.
6. Memory Access Validation and Protection.
7. Page Fault Handling and Demand Paging.
8. Multiple Address Spaces.
9. Page Replacement Algorithms (FIFO and LRU).
10. Backing Store and Page Loading.
11. Testing, Performance Analysis, and Interactive Terminal Interface.

## Learning Objectives

This project aims to provide hands-on experience with:

- Low-level systems programming using C11.
- Computer architecture and MMU fundamentals.
- Virtual memory and address translation mechanisms.
- Bitwise operations and binary data representation.
- Pointers, dynamic memory allocation, and memory ownership.
- Data structure design and implementation.
- Operating system memory management concepts.
- Algorithm implementation and performance evaluation.
- Modular software architecture and system-level debugging.

---

*Developed as an independent systems programming project.*