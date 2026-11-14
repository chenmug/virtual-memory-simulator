#ifndef PAGE_TABLE_ENTRY_H
#define PAGE_TABLE_ENTRY_H

/**
 * @brief Defines the Page Table Entry (PTE) structure and its operations.
 *
 * This module provides an interface for creating and inspecting Page Table Entries.
 *
 * A Page Table Entry (PTE) represents the mapping between a virtual page
 * and a physical memory frame. It also stores permission flags and
 * information about the page's presence in physical memory.
 *
 * Each PTE is represented as a 32-bit unsigned integer with the following layout:
 *
 * | Bits  | Description              |
 * |-------|--------------------------|
 * | 0     | Present                  |
 * | 1     | Read permission          |
 * | 2     | Write permission         |
 * | 3     | Execute permission       |
 * | 4-11  | Reserved                 |
 * | 12-31 | Physical Frame Number    |
 *
 * The physical frame number is stored starting at bit 12.
 */

#include <stdint.h>   // For uint32_t
#include <stdbool.h>  // For bool


// ************** PTE FLAGS **************

#define PTE_PRESENT  (1u << 0)  // Indicates whether the page is present in physical memory.
#define PTE_READ     (1u << 1)  // Read permission for the page.
#define PTE_WRITE    (1u << 2)  // Write permission for the page.
#define PTE_EXECUTE  (1u << 3)  // Execute permission for the page.


// ************ PTE BIT MASKS ************

#define PTE_FRAME_SHIFT       12u          // Number of bits the frame number is shifted.
#define PTE_FLAGS_MASK        0x0000000Fu // Mask for the defined flags.
#define PTE_FRAME_MASK        0xFFFFF000u // Mask for extracting the frame number.
#define PTE_MAX_FRAME_NUMBER  0x000FFFFFu // Maximum frame number representable in 20 bits.


// ************** PTE TYPE **************

/**
 * @brief Represents a 32-bit Page Table Entry.
 *
 * A PTE contains the physical frame number and the associated
 * status and permission flags.
 */
typedef uint32_t PageTableEntry;


// ************** PTE OPERATIONS **************

/**
 * @brief Creates a Page Table Entry.
 *
 * Combines a physical frame number with the specified flags.
 *
 * @param frame_number The physical frame number to store in the PTE.
 * @param flags The status and permission flags to assign to the PTE.
 * @param pte Pointer to the variable where the resulting PTE will be stored.
 *
 * @return true if the PTE was created successfully, false if the input is invalid.
 */
bool pte_create(uint32_t frame_number, uint32_t flags, PageTableEntry* pte);


/**
 * @brief Checks whether the page is present in physical memory.
 *
 * @param pte The Page Table Entry to inspect.
 *
 * @return true if the page is present, false otherwise.
 */
bool pte_is_present(PageTableEntry pte);


/**
 * @brief Checks whether the page allows read access.
 *
 * @param pte The Page Table Entry to inspect.
 *
 * @return true if read permission is enabled, false otherwise.
 */
bool pte_can_read(PageTableEntry pte);


/**
 * @brief Checks whether the page allows write access.
 *
 * @param pte The Page Table Entry to inspect.
 *
 * @return true if write permission is enabled, false otherwise.
 */
bool pte_can_write(PageTableEntry pte);


/**
 * @brief Checks whether the page allows execute access.
 *
 * @param pte The Page Table Entry to inspect.
 *
 * @return true if execute permission is enabled, false otherwise.
 */
bool pte_can_execute(PageTableEntry pte);


/**
 * @brief Extracts the physical frame number from a PTE.
 *
 * @param pte The Page Table Entry to inspect.
 *
 * @return The physical frame number stored in the PTE.
 */
uint32_t pte_get_frame_number(PageTableEntry pte);

#endif /* PAGE_TABLE_ENTRY_H */