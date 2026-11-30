#ifndef PAGE_TABLE_MANAGER_H
#define PAGE_TABLE_MANAGER_H

/**
 * @brief Defines the page table manager interface.
 *
 * This module manages virtual-to-physical page mappings by coordinating
 * the Page Directory and Physical Memory Manager.
 *
 * The Page Table Manager is responsible for:
 * - Creating mappings between virtual pages and physical frames.
 * - Removing existing mappings and releasing their physical frames.
 * - Providing page table lookup and basic address translation through
 *   page table walks.
 *
 * Address translation acceleration through the TLB is handled by the Memory Management Unit (MMU).
 *
 * The manager does not own the Page Directory or Physical Memory.
 * It only maintains pointers to these components and uses their interfaces
 * to perform memory mapping operations.
 */

#include "core/page_directory.h"
#include "core/physical_memory.h"

#include <stdint.h>   // For uint32_t
#include <stdbool.h>  // For bool


// ************** MACROS ***************

#define PAGE_DIRECTORY_SHIFT  22u
#define PAGE_TABLE_SHIFT      12u


/**
 * @brief Represents the page table manager.
 *
 * Contains pointers to the Page Directory and Physical Memory Manager
 * required to manage virtual-to-physical page mappings.
 *
 * The Page Table Manager does not own these resources.
 * Their initialization and destruction are handled by their respective modules.
 */
typedef struct
{
    PageDirectory* page_directory;
    PhysicalMemory* physical_memory;

} PageTableManager;


/**
 * @brief Represents an active virtual-to-physical page mapping.
 *
 * Stores the virtual address identifying the beginning of a mapped page and the physical frame number assigned to that page.
 * This structure is used to retrieve and display active page mappings managed by the Page Table Manager.
 */
typedef struct
{
    uint32_t virtual_address;
    uint32_t physical_frame_number;

} PageMapping;


/**
 * @brief Initializes the page table manager.
 *
 * Associates the manager with an existing Page Directory and
 * Physical Memory Manager.
 *
 * The referenced components must already be initialized and remain
 * valid throughout the lifetime of the Page Table Manager.
 *
 * @param manager Pointer to the PageTableManager to initialize.
 * @param page_directory Pointer to an initialized PageDirectory.
 * @param physical_memory Pointer to an initialized PhysicalMemory.
 *
 * @return true if initialization succeeds, false otherwise.
 */
bool page_table_manager_init(PageTableManager* manager, PageDirectory* page_directory, PhysicalMemory* physical_memory);


/**
 * @brief Creates a mapping between a virtual page and a physical frame.
 *
 * Decodes the virtual address to identify its Page Directory Index
 * and Page Table Index.
 *
 * If the corresponding Page Table does not exist, it is created.
 * A physical frame is then allocated and a Page Table Entry (PTE) is created with the 
 * specified access permissions.
 *
 * The resulting PTE is stored in the corresponding Page Table entry.
 * 
 * Mapping steps:
 * 1. Validate the Page Table Manager.
 * 2. Decode the virtual address into its three components.
 * 3. Retrieve the Page Table using the Page Directory Index.
 * 4. Create the Page Table if it does not exist.
 * 5. Retrieve the corresponding Page Table Entry.
 * 6. Verify that the virtual page is not already mapped.
 * 7. Allocate a physical memory frame.
 * 8. Create a Page Table Entry with the frame number and access flags.
 * 9. Release the allocated frame if PTE creation fails.
 * 10. Store the new PTE in the Page Table.
 *
 * @param manager Pointer to the PageTableManager.
 * @param virtual_address Virtual address identifying the page to map.
 * @param flags Access permission flags for the new Page Table Entry.
 *
 * @return true if the mapping is created successfully, false otherwise.
 */
bool page_table_manager_map_page(PageTableManager* manager, uint32_t virtual_address, uint32_t flags);


/**
 * @brief Removes an existing mapping for a virtual page.
 *
 * Decodes the virtual address to locate the corresponding Page Table and Page Table Entry.
 *
 * If a valid mapping exists, its physical frame is released and the Page Table Entry is cleared.
 * The Page Table itself is not destroyed, even if it becomes empty.
 * 
 * Unmapping steps:
 * 1. Validate the Page Table Manager.
 * 2. Decode the virtual address.
 * 3. Retrieve the corresponding Page Table.
 * 4. Retrieve the corresponding PTE.
 * 5. Verify that the PTE represents a present mapping.
 * 6. Extract the physical frame number from the PTE.
 * 7. Release the physical frame.
 * 8. Clear the PTE.
 *
 * @param manager Pointer to the PageTableManager.
 * @param virtual_address Virtual address identifying the page to unmap.
 *
 * @return true if the mapping is successfully removed, false otherwise.
 */
bool page_table_manager_unmap_page(PageTableManager* manager, uint32_t virtual_address);


/**
 * @brief Performs a basic virtual-to-physical address translation using the page table hierarchy.
 *
 * Decodes the virtual address and traverses the Page Directory and Page Table to locate the 
 * corresponding Page Table Entry.
 *
 * If a present mapping exists, the physical frame number is extracted from the PTE and combined 
 * with the original page offset to calculate he physical address. The associated PTE flags are also returned.
 *
 * This function performs a page table walk only. It does not use the TLB, allocate physical frames, or create Page Tables.
 *
 * The Memory Management Unit (MMU) uses this operation to resolve TLB misses during the address 
 * translation process.
 *
 * Translation steps:
 * 1. Validate the manager and output parameter.
 * 2. Decode the virtual address.
 * 3. Retrieve the corresponding Page Table.
 * 4. Retrieve the corresponding PTE.
 * 5. Verify that the PTE represents a present mapping.
 * 6. Extract the physical frame number.
 * 7. Calculate the physical address using the frame number and page offset and the flags.
 * 8. Store the translated address and translated flags in the output parameters.
 *
 * @param manager Pointer to the PageTableManager.
 * @param virtual_address Virtual address to translate.
 * @param physical_address Output parameter receiving the translated physical address.
 * @param flags Output parameter receiving the PTE flags.
 *
 * @return true if translation succeeds, false otherwise.
 */
bool page_table_manager_translate(PageTableManager* manager, uint32_t virtual_address, uint32_t* physical_address, uint32_t* flags);


/**
 * @brief Checks whether the Page Table Manager is properly initialized.
 *
 * @param manager Pointer to the PageTableManager.
 *
 * @return true if the manager and its referenced components are valid, false otherwise.
 */
bool page_table_manager_is_initialized(const PageTableManager* manager);


/**
 * @brief Retrieves the active virtual-to-physical page mappings.
 *
 * Traverses the Page Directory and its existing Page Tables to locate all Page Table Entries (PTEs) marked as present.
 *
 * For each active mapping, the function extracts:
 * - The virtual page address reconstructed from the Page Directory Index and Page Table Index.
 * - The physical frame number stored in the corresponding PTE.
 *
 * The retrieved mappings are stored in the caller-provided array.
 * The function stops when either all active mappings have been retrieved or the maximum array capacity is reached.
 *
 * @param manager Pointer to an initialized PageTableManager.
 * @param mappings Output array receiving the active page mappings.
 * @param max_mappings Maximum number of mappings that can be stored in the output array.
 *
 * @return Number of mappings successfully retrieved.
 *         Returns 0 if the manager is invalid, the output array is NULL, max_mappings is 0, or no active mappings are found.
 */
uint32_t page_table_manager_get_mappings(const PageTableManager* manager, PageMapping* mappings, uint32_t max_mappings);


#endif /* PAGE_TABLE_MANAGER_H */