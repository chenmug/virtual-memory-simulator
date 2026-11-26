#ifndef MMU_H
#define MMU_H

/**
 * @brief Defines the Memory Management Unit (MMU) interface.
 *
 * The MMU coordinates virtual-to-physical address translation by interacting with the Translation 
 * Lookaside Buffer (TLB) and Page Table Manager.
 *
 * The MMU is responsible for:
 * - Translating virtual addresses into physical addresses.
 * - Checking the TLB for cached address translations.
 * - Performing a page table walk through the Page Table Manager when a TLB miss occurs.
 * - Inserting successful page table translations into the TLB.
 * - Maintaining TLB consistency when virtual page mappings change.
 *
 * The MMU does not own the TLB or Page Table Manager.
 * It only maintains pointers to these components and uses their interfaces to perform address 
 * translation and memory mapping operations.
 *
 * Address translation follows a two-level paging model with:
 * - 32-bit virtual addresses.
 * - 4 KB pages.
 * - A 12-bit page offset.
 */


#include "core/page_table_manager.h"
#include "core/tlb.h"

#include <stdint.h>   // For uint32_t
#include <stdbool.h>  // For bool


// ************** MACROS **************

#define PAGE_OFFSET_BITS  12u
#define PAGE_SIZE  (1u << PAGE_OFFSET_BITS) 
#define PAGE_OFFSET_MASK (PAGE_SIZE - 1u)


/**
 * @brief Represents the Memory Management Unit.
 *
 * Contains pointers to the Page Table Manager and Translation Lookaside Buffer required to 
 * perform virtual-to-physical address translation.
 *
 * The MMU does not own these resources.
 * Their initialization and destruction are handled by their respective modules.
 *
 * Both referenced components must remain valid throughout the lifetime of the MMU.
 */
typedef struct
{
    PageTableManager* page_table_manager;
    TLB* tlb;

} MMU;


/**
 * @brief Initializes the Memory Management Unit.
 *
 * Both components must already be initialized before calling this function.
 * The MMU does not initialize or take ownership of either component.
 *
 * @param mmu Pointer to the MMU instance to initialize.
 * @param page_table_manager Pointer to an initialized PageTableManager.
 * @param tlb Pointer to an initialized TLB.
 *
 * @return true if initialization succeeds, false otherwise.
 */
bool mmu_init(MMU* mmu, PageTableManager* page_table_manager, TLB* tlb);


/**
 * @brief Translates a virtual address into a physical address.
 *
 * Attempts to retrieve the translation from the TLB first.
 *
 * If a TLB hit occurs, the physical frame number and associated flags are retrieved from the cached entry.
 *
 * If a TLB miss occurs, the Page Table Manager performs a page table walk.
 * A successful translation is then inserted into the TLB.
 *
 * The original page offset is preserved during translation.
 *
 * Translation steps:
 * 1. Validate the MMU and output parameters.
 * 2. Decode the virtual address and extract the Virtual Page Number.
 * 3. Search for the virtual page in the TLB.
 * 4. If a TLB hit occurs, retrieve the physical frame number and flags.
 * 5. If a TLB miss occurs, perform a page table walk through the Page Table Manager.
 * 6. Insert the successful translation into the TLB.
 * 7. Combine the physical frame number with the original page offset.
 * 8. Store the physical address and associated flags in the output parameters.
 *
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address to translate.
 * @param physical_address Output parameter receiving the translated physical address.
 * @param flags Output parameter receiving the associated PTE flags.
 *
 * @return true if translation succeeds, false otherwise.
 */
bool mmu_translate(MMU* mmu, uint32_t virtual_address, uint32_t* physical_address, uint32_t* flags);


/**
 * @brief Creates a mapping between a virtual page and a physical frame.
 *
 * If the mapping is created successfully, the corresponding TLB entry is invalidated to prevent 
 * a stale translation from being used.
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address identifying the page to map.
 * @param flags Access permission flags for the new mapping.
 *
 * @return true if the mapping is created successfully, false otherwise.
 */
bool mmu_map_page(MMU* mmu, uint32_t virtual_address, uint32_t flags);


/**
 * @brief Removes an existing mapping for a virtual page.
 *
 * If the mapping is removed successfully, the corresponding TLB entry is invalidated to prevent 
 * access through a stale translation.
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address identifying the page to unmap.
 *
 * @return true if the mapping is successfully removed, false otherwise.
 */
bool mmu_unmap_page(MMU* mmu, uint32_t virtual_address);


/**
 * @brief Invalidates a cached translation in the TLB.
 *
 * Extracts the Virtual Page Number from the supplied virtual address and delegates the 
 * invalidation operation to the TLB.
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address identifying the page to invalidate.
 *
 * @return true if a matching TLB entry is found and invalidated, false otherwise.
 */
bool mmu_invalidate(MMU* mmu, uint32_t virtual_address);


/**
 * @brief Checks whether the MMU is properly initialized.
 *
 * Verifies that the MMU and its referenced components are valid.
 *
 * @param mmu Pointer to the MMU instance.
 *
 * @return true if the MMU and its dependencies are initialized, false otherwise.
 */
bool mmu_is_initialized(const MMU* mmu);


#endif /* MMU_H */