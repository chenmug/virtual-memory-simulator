#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "core/mmu.h"
#include "core/physical_memory.h"
#include "core/tlb.h"


/**
 * @brief Runs the interactive Virtual Memory Simulator dashboard.
 *
 * Initializes the dashboard display and handles user interaction.
 * The dashboard uses the MMU, PhysicalMemory, and TLB to retrieve simulator information and display it.
 *
 * The dashboard does not own these components and must not destroy them.
 *
 * @param mmu Pointer to the initialized MMU.
 * @param physical_memory Pointer to the initialized PhysicalMemory.
 * @param tlb Pointer to the initialized TLB.
 */
void dashboard_run(MMU* mmu, PhysicalMemory* physical_memory, TLB* tlb);

#endif /* DASHBOARD_H */