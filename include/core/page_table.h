#ifndef PAGE_TABLE_H
#define PAGE_TABLE_H

/**
 * @brief Defines the page table interface.
 *
 * This module simulates a page table and manages an array of Page Table Entries (PTEs),
 * where each entry represents the mapping and access permissions of a virtual page. 
 */

#include "core/page_table_entry.h"
#include <stdint.h>   // For uint16_t
#include <stdbool.h>  // For bool


// ************** MACROS **************

#define PAGE_TABLE_ENTRIES 1024u
#define MAX_VALID_INDEX    1023


/**
 * @brief Represents a page table containing 1024 Page Table Entries.
 *
 * Each entry describes the mapping between a virtual page and a physical memory frame.
 */
typedef struct 
{
    PageTableEntry* entries;

} PageTable;


/**
 * @brief Initializes the page table.
 *        Each page table contains 1024 Page Table Entries (PTEs).
 *
 * @param page_table Pointer to the PageTable structure to initialize.
 *
 * @return true if initialization succeeds, false otherwise.
 *         If initialization fails, the page table remains uninitialized
 *         (entries == NULL).
 */
bool page_table_init(PageTable* page_table);


/**
 * @brief Destroys the page table and releases all resources allocated by it.
 * 
 * @param page_table Pointer to the PageTable structure to destroy.
 * 
 *  If NULL, the function does nothing. 
 *  After destruction, the page table is left in an uninitialized state.
 */
void page_table_destroy(PageTable* page_table);


/**
 * @brief Retrieves a pointer to a Page Table Entry at the specified index.
 * 
 * @param page_table Pointer to the PageTable structure.
 * @param index Index of the requested PTE (0-1023).
 * 
 * @return Pointer to the requested PTE if the page table and index are valid, NULL otherwise. 
 */
PageTableEntry* page_table_get_entry(PageTable* page_table, uint16_t index);


/**
 * @brief Checks whether the specified index is within the valid page table range.
 * 
 * @param index Index to validate (0-1023).
 * 
 * @return true if the index is valid, false otherwise. 
 */
bool page_table_is_valid_index(uint16_t index);

#endif /* PAGE_TABLE_H */