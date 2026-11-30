#include "core/mmu.h"
#include <stddef.h>  // For NULL


// *************** MMU INIT ***************

bool mmu_init(MMU* mmu, PageTableManager* page_table_manager, TLB* tlb)
{
    if (mmu == NULL || page_table_manager == NULL || tlb == NULL)
    {
        return false;
    }

    if (!page_table_manager_is_initialized(page_table_manager) || !tlb_is_initialized(tlb))
    {
        return false;
    }

    mmu->page_table_manager = page_table_manager;
    mmu->tlb = tlb;

    return true;
}


// ********** MMU TRANSLATE INFO ***********

bool mmu_translate_info(MMU* mmu, uint32_t virtual_address, MMUTranslationResult* result)
{
    if (!mmu_is_initialized(mmu) || result == NULL)
    {
        return false;
    }

    *result = (MMUTranslationResult){0};
    result->virtual_address = virtual_address;

    VirtualAddressParts address_parts = virtual_address_decode(virtual_address);
    result->address_parts = address_parts;

    uint32_t virtual_page_number = virtual_address >> PAGE_OFFSET_BITS;
    uint32_t offset = address_parts.page_offset;
    uint32_t physical_frame_number = 0;
    uint32_t translated_flags = 0;

    // First, check whether the translation exists in the TLB
    if (tlb_lookup(mmu->tlb, virtual_page_number, &physical_frame_number, &translated_flags))
    {
        result->physical_address = physical_frame_number * PAGE_SIZE + offset;
        result->physical_frame_number = physical_frame_number;
        result->flags = translated_flags;
        result->tlb_hit = true;
        result->success = true;

        return true;
    }

    // TLB miss: perform a page table walk.
    uint32_t translated_address = 0;
    result->page_table_walk = true;

    if (!page_table_manager_translate(mmu->page_table_manager, virtual_address, &translated_address, &translated_flags))
    {
        result->success = false;
        return true;
    }

    // Extract the physical frame number from the translated address.
    result->physical_frame_number = translated_address / PAGE_SIZE;

    // Cache the successful translation in the TLB.
    tlb_insert(mmu->tlb, virtual_page_number, result->physical_frame_number, translated_flags);

    result->physical_address = translated_address;
    result->flags = translated_flags;
    result->success = true;

    return true;
}


// ************* MMU TRANSLATE *************

bool mmu_translate(MMU* mmu, uint32_t virtual_address, uint32_t* physical_address, uint32_t* flags)
{
    if (!mmu_is_initialized(mmu) || physical_address == NULL || flags == NULL)
    {
        return false;
    }

    MMUTranslationResult result;
    if (!mmu_translate_info(mmu, virtual_address, &result))
    {
        return false;
    }

    *physical_address = result.physical_address;
    *flags = result.flags;

    return true;
}


// ************* MMU MAP PAGE **************

bool mmu_map_page(MMU* mmu, uint32_t virtual_address, uint32_t flags)
{
    if (!mmu_is_initialized(mmu))
    {
        return false;
    }

    if (!page_table_manager_map_page(mmu->page_table_manager, virtual_address, flags))
    {
        return false;
    }

    // Remove any potentially stale translation
    mmu_invalidate(mmu, virtual_address);

    return true;
}


// ************ MMU UNMAP PAGE *************

bool mmu_unmap_page(MMU* mmu, uint32_t virtual_address)
{
    if (!mmu_is_initialized(mmu))
    {
        return false;
    }

    if (!page_table_manager_unmap_page(mmu->page_table_manager, virtual_address))
    {
        return false;
    }

    // Remove the cached translation after successful unmapping
    mmu_invalidate(mmu, virtual_address);

    return true;
}


// ************ MMU INVALIDATE *************

bool mmu_invalidate(MMU* mmu, uint32_t virtual_address)
{
    if (!mmu_is_initialized(mmu))
    {
        return false;
    }

    uint32_t virtual_page_number = virtual_address >> PAGE_OFFSET_BITS;

    return (tlb_invalidate(mmu->tlb, virtual_page_number));
}


// ********** MMU IS INITIALIZED ***********

bool mmu_is_initialized(const MMU* mmu)
{
    return mmu != NULL && 
           page_table_manager_is_initialized(mmu->page_table_manager) &&
           tlb_is_initialized(mmu->tlb); 
}