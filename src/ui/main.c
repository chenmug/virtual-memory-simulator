#include "core/physical_memory.h"
#include "core/page_directory.h"
#include "core/page_table_manager.h"
#include "core/tlb.h"
#include "core/mmu.h"
#include "core/page_fault_handler.h"
#include "ui/dashboard.h"

#include <ncurses.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>



/**
 * @brief Holds all components required by the Virtual Memory Simulator.
 *
 * The Simulator structure acts as the central owner of the simulator's
 * core components and manages their initialization and destruction order.
 *
 * Ownership:
 * - Simulator owns the PhysicalMemory.
 * - Simulator owns the PageDirectory.
 * - PageDirectory owns the PageTables it creates.
 * - PageTableManager references PhysicalMemory and PageDirectory, but does not own them.
 * - MMU references PageTableManager and TLB, but does not own them.
 * - PageFaultHandler references the MMU, but does not own it.
 * - TLB uses a fixed-size internal array and requires no dynamic cleanup.
 *
 * The initialization flags track which dynamically allocated components have been successfully 
 * initialized, allowing safe cleanup after partial initialization failures.
 */
typedef struct
{
    PhysicalMemory physical_memory;
    PageDirectory page_directory;
    PageTableManager page_table_manager;
    TLB tlb;
    MMU mmu;
    PageFaultHandler page_fault_handler;
    bool physical_memory_initialized;
    bool page_directory_initialized;

} Simulator;


/**
 * @brief Initializes all core components of the Virtual Memory Simulator.
 *
 * Components are initialized in dependency order:
 * 1. PhysicalMemory
 * 2. PageDirectory
 * 3. PageTableManager
 * 4. TLB
 * 5. MMU
 *
 * PageTableManager and MMU receive references to their dependencies but do not take ownership of them.
 *
 * If initialization fails at any stage, the function returns false.
 * The caller is responsible for calling simulator_destroy() to release any resources that were 
 * successfully initialized.
 *
 * @param simulator Pointer to the Simulator instance.
 *
 * @return true if all components were initialized successfully and false if the pointer is 
 * NULL or any initialization step fails.
 */
static bool simulator_init(Simulator* simulator)
{
    if (simulator == NULL)
    {
        return false;
    }

    simulator->physical_memory_initialized = false;
    simulator->page_directory_initialized = false;

    if (!physical_memory_init(&simulator->physical_memory))
    {
        return false;
    }
    simulator->physical_memory_initialized = true;

    if (!page_directory_init(&simulator->page_directory))
    {
        return false;
    }
    simulator->page_directory_initialized = true;

    if (!page_table_manager_init(&simulator->page_table_manager, &simulator->page_directory, &simulator->physical_memory))
    {
        return false;
    }

    if (!tlb_init(&simulator->tlb))
    {
        return false;
    }

    if (!mmu_init(&simulator->mmu, &simulator->page_table_manager, &simulator->tlb))
    {
        return false;
    }

    if (!page_fault_handler_init(&simulator->page_fault_handler, &simulator->mmu))
    {
        return false;
    }

    return true;
}


/**
 * @brief Releases all dynamically allocated resources owned by the Simulator.
 *
 * Components are no longer used before their dependencies are destroyed.
 * PageDirectory is destroyed before PhysicalMemory because it owns the PageTables, while 
 * PhysicalMemory owns the backing memory and frame allocation bitmap.
 *
 * PageTableManager and MMU do not own resources and therefore require no explicit cleanup.
 * TLB uses a fixed-size array and also requires no explicit cleanup.
 *
 * This function is safe to call after a partially failed initialization.
 *
 * @param simulator Pointer to the Simulator instance.
 */
static void simulator_destroy(Simulator* simulator)
{
    if (simulator == NULL)
    {
        return;
    }

    if (simulator->page_directory_initialized)
    {
        page_directory_destroy(&simulator->page_directory);
    }

    if (simulator->physical_memory_initialized)
    {
        physical_memory_destroy(&simulator->physical_memory);
    }
}


int main(void)
{
    // Initialize the simulator
    Simulator simulator = {0};
    if (!simulator_init(&simulator))
    {
        simulator_destroy(&simulator);
        return EXIT_FAILURE;
    }

    dashboard_run(&simulator.mmu, &simulator.physical_memory, &simulator.tlb, &simulator.page_fault_handler);
    simulator_destroy(&simulator); // Release simulator resources

    return EXIT_SUCCESS;
}