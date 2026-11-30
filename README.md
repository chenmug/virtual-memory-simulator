# Virtual Memory & MMU Simulator

A modular C11-based simulator of a virtual memory management system, modeling the core mechanisms involved in virtual-to-physical address translation and physical memory management.

The project focuses on low-level systems programming, explicit memory representation, bitwise operations, and hardware-inspired memory management components.

**Status:** In Development

**Current Progress:** Physical Memory Manager, Virtual Address Decoder, Page Table Entry, Page Table, Page Directory, Page Table Manager, Translation Lookaside Buffer (TLB), and Memory Management Unit (MMU) implemented, each with an independent unit test suite. A modular ncurses-based terminal dashboard is also implemented, featuring system statistics, physical memory visualization, TLB statistics, translation details, and interactive controls for mapping, unmapping, and translating virtual addresses. Event logging infrastructure is in place, with integration into simulator operations still in development.

## Project Overview

This project aims to simulate a virtual memory subsystem, including the translation of virtual addresses into physical addresses and the management of simulated physical memory.

The simulator models the main stages of a virtual memory translation pipeline, including hierarchical page tables, Translation Lookaside Buffer (TLB) caching, Memory Management Unit (MMU) address translation, and physical frame allocation.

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
- **Detailed Translation Tracking** – Provides detailed information about virtual-to-physical translations, including decoded address components, physical frame information, TLB hit/miss status, and page table walk tracking.
- **TLB Integration and Coherence** – Integrates TLB lookups with page table translation and invalidates cached translations after successful page mapping and unmapping operations.
- **Terminal UI Infrastructure** – Modular ncurses-based terminal interface with dedicated dashboard panels for system statistics, TLB statistics, physical memory visualization, and translation details.
- **Physical Memory Visualization** – Terminal-based memory map displaying the allocation status of all 256 physical memory frames.
- **Event Log Infrastructure** – UI-side circular event log supporting timestamped event storage, retrieval, and chronological display.
- **Unit Testing** – Independent unit test suites implemented using the Unity testing framework.
- **Runtime Safety Checks** – Support for AddressSanitizer and UndefinedBehaviorSanitizer.

### Planned Features

- **Interactive Dashboard Controls** – Keyboard-driven interaction for initiating virtual address translations, inspecting memory mappings, viewing translation details, and navigating dashboard views.
- **Runtime Dashboard Updates** – Dynamically refreshing dashboard panels after simulator operations to reflect changes in memory allocation, TLB statistics, and translation results.
- **Event Logging Integration** – Connecting simulator operations to the event log to record actual translation, TLB, mapping, and unmapping events.
- **Memory Protection** – Read, write, and execute permission checks during memory access.
- **Page Fault Handling** – Demand paging and simulated loading of non-resident pages.
- **Multiple Address Spaces** – Isolated virtual address spaces with independent page tables.
- **Page Replacement Algorithms** – FIFO and LRU page replacement policies.
- **Backing Store** – Simulated storage for pages that are not currently resident in physical memory.
- **Performance Analysis** – Translation statistics, TLB efficiency, page fault rates, and replacement algorithm comparisons.
- **Step-by-Step Translation View** – Interactive visualization of the virtual-to-physical address translation process, including address decomposition, TLB lookup, page table walks, and physical address generation.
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
| MMU | Coordinates address translation through TLB lookups, page table walks on TLB misses, and physical address generation. Maintains TLB consistency by invalidating cached translations after mapping changes. | Implemented |
| Terminal UI Infrastructure | Provides modular ncurses windows and panels for system statistics, TLB statistics, physical memory visualization, translation details, and event log display. | Implemented |
| Dashboard Interaction Layer | Handles keyboard input, simulator operations, dynamic updates, and event logging integration. | Planned |
| Page Fault Handler | Handles non-resident pages, demand paging, and page loading operations. | Planned |
| Memory Access Validation | Validates access permissions and detects protection violations. | Planned |
| Page Replacement Manager | Implements page replacement policies such as FIFO and LRU. | Planned |
| Backing Store | Simulates storage for non-resident pages. | Planned |
| Step-by-Step Translation View | Visualizes the stages of virtual-to-physical address translation, including TLB lookup and page table walks. | Planned |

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
11. Interactive Dashboard Controls and Keyboard Input.
12. Integration Between Dashboard and Simulator Operations.
13. Dynamic Dashboard Updates and Event Logging Integration.
14. Memory Access Validation and Protection.
15. Page Fault Handling and Demand Paging.
16. Multiple Address Spaces.
17. Page Replacement Algorithms (FIFO and LRU).
18. Backing Store and Page Loading.
19. Testing and Performance Analysis.
20. Step-by-Step Translation Visualization.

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