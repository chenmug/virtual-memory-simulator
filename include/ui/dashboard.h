#ifndef DASHBOARD_H
#define DASHBOARD_H

#include "core/mmu.h"
#include "core/physical_memory.h"
#include "core/tlb.h"
#include "core/page_fault_handler.h"


/**
 * @brief Runs the interactive Virtual Memory Simulator dashboard.
 *
 * Initializes the dashboard display and handles user interaction.
 * The dashboard uses the MMU, PageFaultHandler, PhysicalMemory, and TLB to retrieve simulator information, handle page faults, 
 * and display the simulator state.
 *
 * The dashboard does not own these components and must not destroy them.
 *
 * @param mmu Pointer to the initialized MMU.
 * @param physical_memory Pointer to the initialized PhysicalMemory.
 * @param tlb Pointer to the initialized TLB.
 * @param page_fault_handler Pointer to the initialized PageFaultHandler.
 */
void dashboard_run(MMU* mmu, PhysicalMemory* physical_memory, TLB* tlb, PageFaultHandler* page_fault_handler);

#endif /* DASHBOARD_H */