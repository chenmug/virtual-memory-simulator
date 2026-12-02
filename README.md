# Virtual Memory & MMU Simulator

A modular C11-based simulator of a virtual memory management system, modeling the core mechanisms involved in virtual-to-physical address translation and physical memory management.

The project focuses on low-level systems programming, explicit memory representation, bitwise operations, and hardware-inspired memory management components.

**Status:** In Development

**Current Progress:** Physical Memory Manager, Virtual Address Decoder, Page Table Entry, Page Table, Page Directory, Page Table Manager, Translation Lookaside Buffer (TLB), and Memory Management Unit (MMU) implemented, each with an independent unit test suite.

The MMU supports virtual-to-physical address translation, TLB caching, and memory access permission validation, including READ, WRITE, and EXECUTE access types and protection violation detection.

A modular ncurses-based terminal dashboard is also implemented, featuring system statistics, physical memory visualization, TLB statistics, translation details, interactive controls for mapping, unmapping, and translating virtual addresses, and a step-by-step visualization of the translation process, including memory protection checks. Timestamped event logging is integrated with simulator operations, recording mapping, unmapping, translation, and TLB events.

## Project Overview

This project aims to simulate a virtual memory subsystem, including the translation of virtual addresses into physical addresses and the management of simulated physical memory.

The simulator models the main stages of a virtual memory translation pipeline, including hierarchical page tables, Translation Lookaside Buffer (TLB) caching, Memory Management Unit (MMU) address translation, memory access permission validation, and physical frame allocation.

The implementation emphasizes understanding and applying low-level programming concepts in C, including bit-level data representation, pointers, dynamic memory allocation, memory ownership, and modular system design.

## Features & Development Status

### Implemented Features

- **Physical Memory Management** – Simulated physical memory with frame allocation, deallocation, and bitmap-based frame tracking.
- **Controlled Memory Access** – Access to allocated physical frames using frame indices and offsets.
- **Virtual Address Decomposition** – Splitting 32-bit virtual addresses into page directory index, page table index, and page offset.
- **Page Table Entry Encoding** – 32-bit PTE representation with explicit bit-level encoding of physical frame numbers, presence status, and read/write/execute permissions.
- **PTE Validation and Inspection** – Validation of frame numbers and flags, with operations for checking permissions, presence, and extracting physical frame numbers.
- **Page Table Management** – Dynamic allocation and initialization of page tables containing 1024 PTEs, indexed entry access, and resource cleanup.
- **Page Directory Management** – Hierarchical page table organization using 1024 entries containing pointers to page tables, dynamic page table creation, indexed lookup, and ownership-based resource cleanup.
- **Page Mapping and Unmapping** – Creation and removal of virtual-to-physical page mappings, including physical frame allocation and release.
- **Basic Virtual-to-Physical Address Translation** – Page table-based address translation with page offset preservation.
- **Translation Lookaside Buffer (TLB)** – Fixed-capacity translation cache mapping virtual page numbers to physical frame numbers, using an LRU-based replacement policy.
- **TLB Statistics and Management** – Hit/miss tracking, entry invalidation, cache clearing, and statistics reset.
- **Memory Management Unit (MMU)** – Coordinates virtual-to-physical address translation by checking the TLB first and performing a page table walk on TLB misses.
- **Memory Access Protection** – Validates READ, WRITE, and EXECUTE permissions during translation and detects protection violations when an access is not permitted.
- **Detailed Translation Tracking** – Provides detailed information about virtual-to-physical translations, including decoded address components, physical frame information, requested access type, permission flags, translation status, TLB hit/miss status, and page table walk tracking.
- **TLB Integration and Coherence** – Integrates TLB lookups with page table translation and invalidates cached translations after successful page mapping and unmapping operations.
- **Terminal Dashboard** – Modular ncurses-based terminal interface with dedicated panels for system statistics, TLB statistics, physical memory visualization, translation details, and event log display.
- **Interactive Dashboard Controls** – Keyboard-driven controls for mapping, unmapping, and translating virtual addresses, including selection from existing mappings and manual address entry.
- **Runtime Dashboard Updates** – Dashboard panels refresh dynamically to reflect changes in memory mappings, TLB statistics, translation results, and event log entries.
- **Event Logging Integration** – Timestamped circular event log integrated with dashboard operations, recording successful and failed mapping, unmapping, and translation attempts, as well as TLB hits and misses.
- **Step-by-Step Translation View** – Interactive visualization of the virtual-to-physical address translation process, including address decomposition, TLB lookup, page table walks, memory protection checks, and physical address generation.
- **Unit Testing** – Independent unit test suites implemented using the Unity testing framework.
- **Runtime Safety Checks** – Support for AddressSanitizer and UndefinedBehaviorSanitizer.

### Planned Features

- **Page Fault Handling** – Detect and handle non-resident pages, including demand paging and simulated page loading.
- **Multiple Address Spaces** – Isolated virtual address spaces with independent page tables.
- **Page Replacement Algorithms** – FIFO and LRU page replacement policies.
- **Backing Store** – Simulated storage for pages that are not currently resident in physical memory.
- **Performance Analysis** – Translation statistics, TLB efficiency, page fault rates, and replacement algorithm comparisons.
- **Extended Runtime Memory Inspection and Interaction** – Additional functionality for inspecting physical memory, examining translation mappings, and performing supported memory operations through the terminal interface.

## Architecture

The simulator is designed as a set of independent components with clearly defined responsibilities.

| Component | Responsibility | Status |
|---|---|---|
| Virtual Address Decoder | Decomposes virtual addresses into page directory index, page table index, and page offset. | Implemented |
| Page Table Entry | Encodes physical frame numbers, presence status, and access permission flags in a 32-bit entry. | Implemented |
| Page Table | Stores an array of 1024 PTEs representing virtual-to-physical page mappings. Supports dynamic allocation, indexed access, and resource cleanup. | Implemented |
| Page Directory | Stores pointers to page tables, supports dynamic table creation and indexed lookup, and manages the lifecycle of its owned page tables. | Implemented |
| Page Table Manager | Coordinates page mapping and unmapping, physical frame allocation and release, and page table management. | Implemented |
| Physical Memory Manager | Manages simulated physical memory and physical frame allocation. | Implemented |
| TLB | Caches recent virtual page to physical frame translations using an LRU replacement policy. Tracks hits and misses. | Implemented |
| MMU | Coordinates address translation through TLB lookups, page table walks on TLB misses, permission validation, and physical address generation. Maintains TLB consistency by invalidating cached translations after mapping changes. | Implemented |
| Memory Access Protection | Validates READ, WRITE, and EXECUTE permissions and reports protection violations when requested access is not allowed. | Implemented |
| Terminal UI Infrastructure | Provides modular ncurses windows and panels for system statistics, TLB statistics, physical memory visualization, translation details, and event log display. | Implemented |
| Dashboard Interaction Layer | Handles keyboard input, mapping, unmapping, address translation, dashboard updates, and event logging. | Implemented |
| Step-by-Step Translation View | Visualizes address decomposition, TLB lookup, page table walks, memory protection checks, and physical address generation. | Implemented |
| Page Fault Handler | Handles non-resident pages, demand paging, and page loading operations. | Planned |
| Page Replacement Manager | Implements page replacement policies such as FIFO and LRU. | Planned |
| Backing Store | Simulates storage for non-resident pages. | Planned |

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

### Build and Run the Simulator

Build the simulator:

```bash
make simulator
```

Build and launch the terminal dashboard:

```bash
make run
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
- **Memory Analysis:** AddressSanitizer and UndefinedBehaviorSanitizer
- **Terminal UI:** ncurses

## Design Principles

- **Modular Architecture** – Independent components with well-defined interfaces and responsibilities.
- **Explicit Memory Representation** – Direct control over memory structures and bit-level data encoding.
- **Memory Ownership** – Clear allocation, deallocation, and ownership responsibilities.
- **Separation of Concerns** – Each component is responsible for a distinct part of the memory management subsystem.
- **UI/Core Separation** – Keeping the terminal interface separate from the core memory management components.
- **Invariant Validation** – Enforcing memory management invariants and detecting invalid mappings or inconsistent internal states.
- **Resource Safety** – Handling allocation failures and releasing resources when operations cannot be completed.
- **Testability** – Designing components with clear interfaces and independently testable behavior.

## Project Scope

This is a standalone software simulation of a virtual memory management subsystem.

The simulator models virtual address translation, hierarchical page tables, and physical memory using data structures allocated within a regular user-space process. It does not modify the host operating system's page tables or directly interact with physical hardware.

The initial implementation uses:

- A 32-bit virtual address model.
- 4KB pages.
- A two-level page table structure, with 10 bits for each page table index and 12 bits for the page offset.
- 1MB of simulated physical memory, divided into 256 frames of 4KB each.
- A fixed-capacity TLB containing 16 translation entries, using LRU for entry replacement.

The initial architecture provides a foundation for future extensions and additional memory configurations.

## Development Roadmap

1. **Physical Memory Manager** – Implemented.
2. **Virtual Address Decomposition** – Implemented.
3. **Page Table Entry Encoding** – Implemented.
4. **Page Table Implementation** – Implemented.
5. **Page Directory Implementation** – Implemented.
6. **Page Table Manager** – Implemented.
7. **Translation Lookaside Buffer (TLB)** – Implemented.
8. **Memory Management Unit (MMU)** – Implemented.
9. **TLB Integration with the MMU** – Implemented.
10. **Terminal UI Infrastructure and Physical Memory Visualization** – Implemented.
11. **Interactive Dashboard, Simulator Integration, and Event Logging** – Implemented.
12. **Step-by-Step Translation Visualization** – Implemented.
13. **Memory Access Validation and Protection** – Implemented.
14. Page Fault Handling and Demand Paging.
15. Multiple Address Spaces.
16. Page Replacement Algorithms (FIFO and LRU).
17. Backing Store and Page Loading.
18. Testing and Performance Analysis.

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
- Terminal-based system visualization using ncurses.

---

*Developed as an independent systems programming project.*