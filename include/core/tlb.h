#ifndef TLB_H
#define TLB_H


/**
 * @brief Defines the Translation Lookaside Buffer (TLB) interface.
 *
 * The TLB is a small, fast cache that stores recently used virtual-to-physical
 * address translations.
 *
 * Each entry maps a Virtual Page Number (VPN) to a Physical Frame Number (PFN),
 * along with the associated page permissions.
 *
 * The TLB uses an LRU (Least Recently Used) replacement policy:
 * when the buffer is full, the entry that has not been accessed for the
 * longest time is replaced.
 */

#include <stdint.h>   // For uint16_t, uint32_t
#include <stdbool.h>  // For bool


// ************** MACROS **************

#define TLB_CAPACITY 16u  // Maximum number of entries stored in the TLB


/**
 * @brief Represents a single TLB entry.
 *
 * Stores a mapping between a virtual page and a physical frame,
 * along with page permissions and LRU metadata.
 */
typedef struct
{
    uint32_t virtual_page_number;    // Virtual Page Number (VPN) used as the lookup key
    uint32_t physical_frame_number;  // Physical Frame Number (PFN) mapped to the virtual page
    uint32_t flags;                  // Page status and permission flags (Present, Read, Write, Execute)
    uint64_t last_used;              // Sequence number of the most recent access to this entry, used for LRU replacement
    bool valid;                      // Indicates whether this entry currently contains a valid translation

} TLBEntry;


/**
 * @brief Represents the Translation Lookaside Buffer.
 *
 * Stores cached virtual-to-physical address translations and maintains access metadata and lookup statistics.
 */
typedef struct
{
    TLBEntry entries[TLB_CAPACITY];  // Fixed-size array containing the cached translations
    uint64_t access_counter;         // Global access counter used to assign LRU timestamps to entries
    uint64_t hits;                   // Total number of successful TLB lookups
    uint64_t misses;                 // Total number of unsuccessful TLB lookups
    bool initialized;                // Indicates whether the TLB has been successfully initialized.

} TLB;


/**
 * @brief Represents TLB lookup statistics.
 */
typedef struct
{
    uint64_t hits;    // Total number of successful TLB lookups
    uint64_t misses;  // Total number of unsuccessful TLB lookups

} TLBStats;



/**
 * @brief Initializes a TLB.
 *
 * Resets all entries, access counters, and statistics.
 *
 * @param tlb Pointer to the TLB instance.
 *
 * @return true if initialization succeeds, false if tlb is NULL.
 */
bool tlb_init(TLB* tlb);


/**
 * @brief Clears all entries from the TLB.
 *
 * Invalidates every entry while preserving the accumulated statistics.
 *
 * @param tlb Pointer to the TLB instance.
 */
void tlb_clear(TLB* tlb);


/**
 * @brief Looks up a virtual page number in the TLB.
 *
 * If a valid entry is found, its physical frame number and flags are returned.
 * The entry's LRU timestamp is updated.
 *
 * Every lookup updates the corresponding hit or miss counter.
 *
 * A lookup miss is not considered an error.
 *
 * @param tlb Pointer to the TLB instance.
 * @param virtual_page_number Virtual page number to look up.
 * @param physical_frame_number Output pointer for the physical frame number.
 * @param flags Output pointer for the entry flags.
 *
 * @return true if the translation is found, false otherwise.
 */
bool tlb_lookup(TLB* tlb, uint32_t virtual_page_number, uint32_t* physical_frame_number, uint32_t* flags);


/**
 * @brief Inserts a virtual-to-physical translation into the TLB.
 *
 * If an entry with the same virtual page number already exists, its mapping and metadata are updated.
 *
 * If an invalid entry is available, it is used. Otherwise, the least recently used entry is replaced.
 *
 * @param tlb Pointer to the TLB instance.
 * @param virtual_page_number Virtual page number.
 * @param physical_frame_number Physical frame number.
 * @param flags Page permissions and status flags.
 *
 * @return true if the entry is inserted successfully, false otherwise.
 */
bool tlb_insert(TLB* tlb, uint32_t virtual_page_number, uint32_t physical_frame_number, uint32_t flags);


/**
 * @brief Invalidates a specific TLB entry.
 *
 * Searches for the entry associated with the given virtual page number and marks it as invalid.
 *
 * @param tlb Pointer to the TLB instance.
 * @param virtual_page_number Virtual page number to invalidate.
 *
 * @return true if an entry was found and invalidated, false otherwise.
 */
bool tlb_invalidate(TLB* tlb, uint32_t virtual_page_number);


/**
 * @brief Retrieves the current TLB access statistics.
 *
 * @param tlb Pointer to the TLB instance.
 * @param stats Output pointer for the statistics.
 *
 * @return true if the statistics are retrieved successfully, false if an input pointer is NULL.
 */
bool tlb_get_stats(const TLB* tlb, TLBStats* stats);


/**
 * @brief Resets the TLB access statistics.
 *
 * Does not invalidate entries or modify LRU metadata.
 *
 * @param tlb Pointer to the TLB instance.
 */
void tlb_reset_stats(TLB* tlb);


/**
 * @brief Checks whether the TLB has been successfully initialized.
 *
 * @param tlb Pointer to the TLB instance.
 *
 * @return true if the TLB is not NULL and has been initialized, false otherwise.
 */
bool tlb_is_initialized(const TLB* tlb);

#endif /* TLB_H */