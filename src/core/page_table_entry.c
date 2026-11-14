#include "core/page_table_entry.h"
#include <stddef.h>  // For NULL


// **************** PTE CREATE *****************

bool pte_create(uint32_t frame_number, uint32_t flags, PageTableEntry* pte)
{
    if (pte == NULL)
    {
        return false;
    }

    if (frame_number > PTE_MAX_FRAME_NUMBER)
    {
        return false;
    }

    if ((flags & ~PTE_FLAGS_MASK) != 0u)
    {
        return false;
    }

    *pte = (frame_number << PTE_FRAME_SHIFT) | flags;

    return true;
}


// ************** PTE IS PRESENT ***************

bool pte_is_present(PageTableEntry pte)
{
    return (pte & PTE_PRESENT) != 0u;
}


// *************** PTE CAN READ ****************

bool pte_can_read(PageTableEntry pte)
{
    return (pte & PTE_READ) != 0u;
}


// *************** PTE CAN WRITE ***************

bool pte_can_write(PageTableEntry pte)
{
    return (pte & PTE_WRITE) != 0u;
}

// ************** PTE CAN EXECUTE **************

bool pte_can_execute(PageTableEntry pte)
{
    return (pte & PTE_EXECUTE) != 0u;
}

// ************ PTE GET FRAME NUMBER ***********

uint32_t pte_get_frame_number(PageTableEntry pte)
{
    return (pte & PTE_FRAME_MASK) >> PTE_FRAME_SHIFT;
}