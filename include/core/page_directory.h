#ifndef PAGE_DIRECTORY_H
#define PAGE_DIRECTORY_H

/**
 * @brief Defines the page directory interface.
 *
 * This module provides an interface for managing a page directory, which contains pointers 
 * to page tables.
 *
 * The PageDirectory takes ownership of newly created PageTables and is responsible for 
 * releasing all allocated page tables.
 *
 * Each entry corresponds to a Page Directory Index and points to a
 * Page Table, or is NULL if no page table has been allocated for that entry.
 *
 * The page directory contains 1024 entries, matching the 10-bit
 * Page Directory Index in the virtual address format.
 */

#include "core/page_table.h"
#include <stdint.h>   // For uint16_t
#include <stdbool.h>  // For bool


// ************** MACROS **************

#define PAGE_DIRECTORY_ENTRIES 1024u


/**
 * @brief Represents a page directory containing pointers to page tables.
 *
 * The directory consists of 1024 entries. Each entry points to a Page Table
 * or is NULL if no Page Table has been allocated for that entry.
 */
typedef struct
{
    PageTable** entries;

} PageDirectory;


/**
 * @brief Initializes a page directory.
 *
 * Allocates memory for the page directory entries and initializes
 * all entries to NULL.
 *
 * @param page_directory Pointer to the PageDirectory to initialize.
 * 
 * @return true if initialization succeeds, false otherwise.
 */
bool page_directory_init(PageDirectory* page_directory);


/**
 * @brief Destroys a page directory and its page tables.
 *
 * Releases all allocated page tables owned by the directory,
 * including their internal entries, and frees the directory entries array.
 *
 * @param page_directory Pointer to the PageDirectory to destroy.
 */
void page_directory_destroy(PageDirectory* page_directory);


/**
 * @brief Creates and initializes a page table at the specified directory index.
 *
 * Allocates memory for a new PageTable, initializes its entries,
 * and stores its pointer in the corresponding page directory entry.
 *
 * The PageDirectory takes ownership of the newly created PageTable
 * and is responsible for destroying it.
 *
 * @param page_directory Pointer to the PageDirectory.
 * @param index Page Directory Index where the new PageTable will be stored.
 * 
 * @return true if the page table is created successfully, false otherwise.
 */
bool page_directory_create_table(PageDirectory* page_directory, uint16_t index);


/**
 * @brief Retrieves a page table from the directory.
 *
 * Returns the Page Table pointer stored at the specified index.
 * Returns NULL if the index is invalid or no Page Table exists at that entry.
 *
 * @param page_directory Pointer to the PageDirectory.
 * @param index Page Directory Index.
 * 
 * @return Pointer to the Page Table, or NULL if unavailable.
 */
PageTable* page_directory_get_table(PageDirectory* page_directory, uint16_t index);


/**
 * @brief Checks whether a page directory index is valid.
 *
 * @param index Page Directory Index to validate.
 * 
 * @return true if the index is within the valid range, false otherwise.
 */
bool page_directory_is_valid_index(uint16_t index);


#endif /* PAGE_DIRECTORY_H */