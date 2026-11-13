#ifndef VIRTUAL_ADDRESS_H
#define VIRTUAL_ADDRESS_H

/**
 * @brief Defines the virtual address decoding interface.
 *
 * This module is responsible for decomposing a virtual address into
 * its fields, which are subsequently used for address translation.
 *
 * Virtual memory model:
 * - Virtual address size: 32 bits.
 * - Page size: 4 KB.
 * - Page table structure: Two-level paging.
 *
 * The virtual address is divided into three fields:
 * - Page Directory Index: 10 bits, identifies an entry in the page directory.
 * - Page Table Index: 10 bits, identifies an entry in the page table.
 * - Page Offset: 12 bits, identifies a byte within the page.
 */

 #include <stdint.h>   // For uint16_t


// ************** MACROS **************

#define VIRTUAL_ADDRESS_BITS       32         // The number of bits in the virtual address.
#define PAGE_SIZE                  4096u      // // The page size in bytes.
#define PAGE_DIRECTORY_INDEX_BITS  10         // The number of bits in the page directory index.
#define PAGE_TABLE_INDEX_BITS      10         // The number of bits in the page table index.
#define PAGE_OFFSET_BITS           12         // The number of bits in the page offset.

#define BIT_MASK(bits) ((1u << (bits)) - 1u)  // The calculation of the bit mask.


/**
 * @brief Represents the decoded fields of a virtual address.
 *
 * Contains the page directory index (10 bits), page table index (10 bits),
 * and page offset (12 bits).
 */
 typedef struct 
 {
    uint16_t page_directory_index;
    uint16_t page_table_index;
    uint16_t page_offset;

 } VirtualAddressParts;
 

 /**
 * @brief A function that receives a virtual address and returns its decomposition.
 *
 * @param virtual_address The virtual address to decode.
 *
 * @return A VirtualAddressParts structure containing the decoded fields.
 */
 VirtualAddressParts virtual_address_decode(uint32_t virtual_address);


#endif /* VIRTUAL_ADDRESS_H */