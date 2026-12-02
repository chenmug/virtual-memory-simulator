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
#include "core/virtual_address.h"

#include <stdint.h>   // For uint32_t
#include <stdbool.h>  // For bool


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
 * @brief Defines the type of memory access requested by the CPU.
 */
typedef enum
{
    MEMORY_ACCESS_READ,      // The CPU requests to read data from memory
    MEMORY_ACCESS_WRITE,     // The CPU requests to write data to memory
    MEMORY_ACCESS_EXECUTE    // The CPU requests to fetch an instruction from memory

} MemoryAccessType;


/**
 * @brief Represents the possible outcomes of a memory access translation.
 *
 * Distinguishes between a successful translation, a page fault caused by a missing or non-present page, and a protection 
 * violation caused by insufficient access permissions.
 */
typedef enum
{
    MMU_TRANSLATION_SUCCESS,               // Translation and access permissions are valid
    MMU_TRANSLATION_PAGE_FAULT,            // The requested page is not present
    MMU_TRANSLATION_PROTECTION_VIOLATION   // The requested access is not permitted

} MMUTranslationStatus;


/**
 * @brief Stores detailed information about a virtual-to-physical address translation for
 *        the terminal interface.
 */
typedef struct
{
    uint32_t virtual_address;          // The original virtual address requested for translation.
    uint32_t physical_address;         // The resulting physical address after a successful translation.
    VirtualAddressParts address_parts; // The decoded virtual address components: page directory index, page table index, and page offset.
    uint32_t physical_frame_number;    // The physical frame number containing the translated address.
    uint32_t flags;                    // The page permissions and status flags associated with the mapping.
    MMUTranslationStatus status;       // The status of the memory access translation.
    MemoryAccessType access_type;      // The type of memory access requested (READ, WRITE, or EXECUTE).
    bool tlb_hit;                      // Indicates whether the translation was found in the TLB.
    bool page_table_walk;              // Indicates whether the Page Table Manager was accessed to resolve the translation.
    bool success;                      // Indicates whether the virtual-to-physical translation succeeded.
    
} MMUTranslationResult;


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
 * Uses mmu_translate_info() to perform the translation and retrieve detailed translation information.
 * Stores the resulting physical address and associated PTE flags in the provided output parameters.
 *
 * The translation first checks the TLB. On a TLB miss, the Page Table Manager performs a page 
 * table walk. Successful translations are inserted into the TLB.
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address to translate.
 * @param access_type Requested memory access type (READ, WRITE, or EXECUTE).
 * @param physical_address Output parameter receiving the translated physical address.
 * @param flags Output parameter receiving the associated PTE flags.
 *
 * @return true if the translation succeeds, false otherwise.
 */
bool mmu_translate(MMU* mmu, uint32_t virtual_address, MemoryAccessType access_type, uint32_t* physical_address, uint32_t* flags);


/**
 * @brief Translates a virtual address and validates the requested memory access.
 *
 * Retrieves the page mapping from the TLB or performs a page table walk on a TLB miss. 
 * Successful mappings are cached in the TLB.
 *
 * After retrieving the physical frame number and PTE flags, the MMU checks whether the requested access is permitted.
 * The result status indicates whether the operation succeeded, encountered a page fault, or caused a protection violation.
 * The physical address is calculated only if access is permitted.
 *
 * Translation steps:
 * 1. Validate the MMU, access type, and result parameter.
 * 2. Initialize the result structure and decode the virtual address.
 * 3. Extract the Virtual Page Number and page offset.
 * 4. Search for the virtual page in the TLB.
 * 5. On a TLB hit, retrieve the physical frame number and flags.
 * 6. On a TLB miss, perform a page table walk through the Page Table Manager.
 * 7. If no valid mapping exists, record a page fault.
 * 8. Insert a successful page table translation into the TLB.
 * 9. Check whether the requested memory access is permitted by the PTE flags.
 * 10. If access is denied, record a protection violation.
 * 11. If access is permitted, combine the physical frame number with
 *     the page offset to calculate the physical address.
 * 12. Store the final translation details and status in the result structure.
 *
 * @param mmu Pointer to the MMU instance.
 * @param virtual_address Virtual address to translate.
 * @param access_type Requested memory access type (READ, WRITE, or EXECUTE).
 * @param result Output parameter receiving the detailed translation information.
 *
 * @return true if the MMU successfully processes the request and records its result, including page faults or protection violations.
 *         false if the MMU is uninitialized or the input parameters are invalid.
 */
bool mmu_translate_info(MMU* mmu, uint32_t virtual_address, MemoryAccessType access_type, MMUTranslationResult* result);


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