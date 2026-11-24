#include "core/tlb.h"
#include "core/page_table_entry.h"
#include <stddef.h>  // For NULL
#include <string.h>  // For memset


// ************** TLB INIT **************

bool tlb_init(TLB* tlb)
{
    if (tlb == NULL)
    {
        return false;
    }

    memset(tlb, 0, sizeof(*tlb));
    tlb->initialized = true;
    
    return true;
}


// ************* TLB CLEAR **************

void tlb_clear(TLB* tlb)
{
    if (tlb == NULL)
    {
        return;
    }

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        tlb->entries[i].valid = false;
    }
}


// ************ TLB LOOKUP **************

bool tlb_lookup(TLB* tlb, uint32_t virtual_page_number, uint32_t* physical_frame_number, uint32_t* flags)
{
    if (tlb == NULL || physical_frame_number == NULL || flags == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        if (tlb->entries[i].valid && tlb->entries[i].virtual_page_number == virtual_page_number)
        {
            tlb->hits++;
            tlb->access_counter++;
            tlb->entries[i].last_used = tlb->access_counter;

            *physical_frame_number = tlb->entries[i].physical_frame_number;
            *flags = tlb->entries[i].flags;

            return true;
        }
    }

    tlb->misses++;

    return false;
}


// ************ TLB INSERT **************

bool tlb_insert(TLB* tlb, uint32_t virtual_page_number, uint32_t physical_frame_number, uint32_t flags)
{
    if (tlb == NULL)
    {
        return false;
    }

    if ((flags & PTE_PRESENT) == 0 || (flags & ~PTE_FLAGS_MASK) != 0 || physical_frame_number > PTE_MAX_FRAME_NUMBER)
    {
        return false;
    }

    size_t target_index = TLB_CAPACITY;

    // Search for an existing entry 
    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        if (tlb->entries[i].valid && tlb->entries[i].virtual_page_number == virtual_page_number)
        {
            target_index = i;
            break;
        }
    }

    // Search for an invalid entry
    if (target_index == TLB_CAPACITY)
    {
        for (size_t i = 0; i < TLB_CAPACITY; ++i)
        {
            if (!tlb->entries[i].valid)
            {
                target_index = i;
                break;
            }
        }
    }

    // If TLB is full, replace LRU entry
    if (target_index == TLB_CAPACITY)
    {
        target_index = 0;

        for (size_t i = 1; i < TLB_CAPACITY; i++)
        {
            if (tlb->entries[i].last_used < tlb->entries[target_index].last_used)
            {
                target_index = i;
            }
        }
    }

    tlb->access_counter++;

    // Insert or update the entry
    tlb->entries[target_index].virtual_page_number = virtual_page_number;
    tlb->entries[target_index].physical_frame_number = physical_frame_number;
    tlb->entries[target_index].flags = flags;
    tlb->entries[target_index].last_used = tlb->access_counter;
    tlb->entries[target_index].valid = true;

    return true;
}


// ********** TLB INVALIDATE ************

bool tlb_invalidate(TLB* tlb, uint32_t virtual_page_number)
{
    if (tlb == NULL)
    {
        return false;
    }

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        if (tlb->entries[i].valid && tlb->entries[i].virtual_page_number == virtual_page_number)
        {
            tlb->entries[i].valid = false;

            return true;
        }
    }

    return false;
}


// *********** TLB GET STATS ************

bool tlb_get_stats(const TLB* tlb, TLBStats* stats)
{
    if (tlb == NULL || stats == NULL)
    {
        return false;
    }

    stats->hits = tlb->hits;
    stats->misses = tlb->misses;

    return true;
}


// ********** TLB RESET STATS ***********

void tlb_reset_stats(TLB* tlb)
{
    if (tlb == NULL)
    {
        return;
    }

    tlb->hits = 0;
    tlb->misses = 0;
}


// ********* TLB IS INITIALIZED *********

bool tlb_is_initialized(const TLB* tlb)
{
    return (tlb != NULL && tlb->initialized);
}