# Virtual Memory & MMU Simulator

A modular C11-based simulator of a virtual memory management system, modeling the core mechanisms involved in virtual-to-physical address translation, physical memory management, and memory access handling.

The project focuses on low-level systems programming, explicit memory representation, bitwise operations, and hardware-inspired memory management components.

**Status:** In Development

## Project Overview

This project aims to simulate a virtual memory subsystem, including the translation of virtual addresses into physical addresses and the management of simulated physical memory.

The simulator models the main stages of a virtual memory translation pipeline, including hierarchical page tables, Translation Lookaside Buffer (TLB) caching, page fault handling, physical frame allocation, and page replacement algorithms.

The implementation emphasizes understanding and applying low-level programming concepts in C, including bit-level data representation, pointers, dynamic memory allocation, memory ownership, and modular system design.

## Planned Features

- **Virtual Address Translation** – Virtual address decomposition, VPN and offset extraction, and physical address reconstruction.
- **Hierarchical Page Tables** – Multi-level page table structures for mapping virtual pages to physical frames.
- **Page Table Entry Encoding** – Explicit bit-level representation of page table entries using bitwise operations and masks.
- **Physical Memory Management** – Simulated physical memory, frame allocation, deallocation, and usage tracking.
- **Translation Lookaside Buffer (TLB)** – Configurable translation cache with hit/miss tracking and configurable replacement policies.
- **Page Fault Handling** – Demand paging and simulated loading of non-resident pages.
- **Memory Protection** – Read, write, and execute permission checks.
- **Multiple Address Spaces** – Isolated virtual address spaces with independent page tables.
- **Page Replacement Algorithms** – FIFO and LRU page replacement policies.
- **Backing Store** – Simulated storage for pages that are not currently resident in physical memory.
- **Performance Analysis** – Translation statistics, TLB efficiency, page fault rates, and replacement algorithm comparisons.
- **Interactive Terminal Interface** – Runtime monitoring, memory inspection, and step-by-step execution.

## Architecture

The simulator is designed as a set of independent components with clearly defined responsibilities.

| Component | Responsibility |
|---|---|
| Address Translation Engine | Coordinates virtual-to-physical address translation. |
| Page Table Manager | Creates, manages, and traverses hierarchical page tables. |
| Physical Memory Manager | Manages simulated physical memory and physical frame allocation. |
| TLB | Caches recent virtual-to-physical address translations. |
| Page Fault Handler | Handles non-resident pages, demand paging, and page loading operations. |
| Memory Access Validation | Validates access permissions and detects protection violations. |
| Page Replacement Manager | Implements page replacement policies such as FIFO and LRU. |
| Backing Store | Simulates persistent storage for non-resident pages. |
| Terminal Interface | Provides runtime visualization, memory inspection, and interaction with the simulator. |

## Technical Stack

- **Language:** C11
- **Platform:** Linux
- **Build System:** GNU Make
- **Debugging:** GDB
- **Testing:** Unit and integration tests
- **Memory Analysis:** AddressSanitizer and Valgrind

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

The initial implementation will use a configurable virtual memory model, with support for hierarchical page tables and simulated physical memory.

## Development Roadmap

1. Virtual address decomposition and reconstruction.
2. Simulated physical memory and frame allocator.
3. Hierarchical page table implementation.
4. Page Table Entry (PTE) bit-level encoding and decoding.
5. TLB implementation and lookup operations.
6. Virtual-to-physical address translation pipeline.
7. Memory access validation and permission checks.
8. Page fault handling and demand paging.
9. Multiple address spaces and process isolation.
10. Memory protection and access violation handling.
11. FIFO and LRU page replacement algorithms.
12. Backing store and page loading.
13. TLB invalidation and address-space switching.
14. Unit tests, integration tests, and memory safety validation.
15. Interactive terminal dashboard and memory inspector.
16. Performance measurement and workload analysis.

## Learning Objectives

This project aims to provide hands-on experience with:

- Low-level systems programming using C11.
- Computer architecture and MMU fundamentals.
- Virtual memory and address translation mechanisms.
- Bitwise operations and binary data representation.
- Pointers, dynammic memory allocation, and memory ownership.
- Data structure design and implementation.
- Operating system memory management concepts.
- Algorithm implementation and performance evaluation.
- Modular software architecture and system-level debugging.

---

*Developed as an independent systems programming project.*