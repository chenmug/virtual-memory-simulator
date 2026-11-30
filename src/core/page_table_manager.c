#include "core/page_table_manager.h"
#include "core/virtual_address.h"
#include "core/page_table_entry.h"
#include <stddef.h>  // For NULL


// ********** PAGE TABLE MANAGER INIT ***********

bool page_table_manager_init(PageTableManager* manager, PageDirectory* page_directory, PhysicalMemory* physical_memory)
{
    if (manager == NULL || page_directory == NULL || page_directory->entries == NULL ||
        physical_memory == NULL || physical_memory->memory == NULL || physical_memory->frame_bitmap == NULL)
    {
        return false;
    }

    if (manager->page_directory != NULL || manager->physical_memory != NULL)
    {
        return false;
    }

    manager->page_directory = page_directory;
    manager->physical_memory = physical_memory;

    return true;
}


// ******** PAGE TABLE MANAGER MAP PAGE *********

bool page_table_manager_map_page(PageTableManager* manager, uint32_t virtual_address, uint32_t flags)
{
    if (!page_table_manager_is_initialized(manager))
    {
        return false;
    }

    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    PageTable* page_table = page_directory_get_table(manager->page_directory, parts.page_directory_index);
    if (page_table == NULL)
    {
        if (!page_directory_create_table(manager->page_directory, parts.page_directory_index))
        {
            return false;
        }

        page_table = page_directory_get_table(manager->page_directory, parts.page_directory_index);
        if (page_table == NULL)
        {
            return false;
        }
    }

    PageTableEntry* pte = page_table_get_entry(page_table, parts.page_table_index);
    if (pte == NULL)
    {
        return false;
    }

    if (pte_is_present(*pte))
    {
        return false;
    }

    uint32_t frame_number;

    if (!physical_memory_allocate_frame(manager->physical_memory, &frame_number))
    {
        return false;
    }

    // Ensure that every newly created mapping is marked as present.
    flags |= PTE_PRESENT;

    PageTableEntry new_pte;
    
    if (!pte_create(frame_number, flags, &new_pte))
    {
        physical_memory_free_frame(manager->physical_memory, frame_number);

        return false;
    }

    *pte = new_pte;

    return true;
}


// ******* PAGE TABLE MANAGER UNMAP PAGE ********

bool page_table_manager_unmap_page(PageTableManager* manager, uint32_t virtual_address)
{
    if (!page_table_manager_is_initialized(manager))
    {
        return false;
    }

    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    PageTable* page_table = page_directory_get_table(manager->page_directory, parts.page_directory_index);
    if (page_table == NULL)
    {
        return false;
    }

    PageTableEntry* pte = page_table_get_entry(page_table, parts.page_table_index);
    if (pte == NULL || !pte_is_present(*pte))
    {
        return false;
    }

    uint32_t frame_number = pte_get_frame_number(*pte);
    if (!physical_memory_free_frame(manager->physical_memory, frame_number))
    {
        return false;
    }

    *pte = 0;

    return true;
}


// ******** PAGE TABLE MANAGER TRANSLATE ********

bool page_table_manager_translate(PageTableManager* manager, uint32_t virtual_address, uint32_t* physical_address, uint32_t* flags)
{
    if (!page_table_manager_is_initialized(manager) || physical_address == NULL || flags == NULL)
    {
        return false;
    }

    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    PageTable* page_table = page_directory_get_table(manager->page_directory, parts.page_directory_index);
    if (page_table == NULL)
    {
        return false;
    }

    PageTableEntry* pte = page_table_get_entry(page_table, parts.page_table_index);
    if (pte == NULL || !pte_is_present(*pte))
    {
        return false;
    }

    uint32_t frame_number = pte_get_frame_number(*pte);
    uint32_t translated_address = (frame_number * FRAME_SIZE) + parts.page_offset;
    uint32_t translated_flags = *pte & PTE_FLAGS_MASK;

    *physical_address = translated_address;
    *flags = translated_flags;

    return true;
}


// ***** PAGE TABLE MANAGER IS INITIALIZED ******

bool page_table_manager_is_initialized(const PageTableManager* manager)
{
    return manager != NULL &&
           manager->page_directory != NULL &&
           manager->page_directory->entries != NULL &&
           manager->physical_memory != NULL &&
           manager->physical_memory->memory != NULL &&
           manager->physical_memory->frame_bitmap != NULL;
}


// ****** PAGE TABLE MANAGER GET MAPPINGS *******

uint32_t page_table_manager_get_mappings(const PageTableManager* manager, PageMapping* mappings, uint32_t max_mappings)
{
    if (!page_table_manager_is_initialized(manager) || mappings == NULL || max_mappings == 0)
    {
        return 0;
    }

    uint32_t mapping_count = 0;

    for (size_t directory_index = 0; directory_index < PAGE_DIRECTORY_ENTRIES; ++directory_index)
    {
        PageTable* page_table = page_directory_get_table(manager->page_directory, (uint16_t)directory_index);
        
        if (page_table == NULL)
        {
            continue;
        }

        for (size_t table_index = 0; table_index < PAGE_TABLE_ENTRIES; ++table_index)
        {
            PageTableEntry* pte = page_table_get_entry(page_table, (uint16_t)table_index);

            if (pte == NULL || !pte_is_present(*pte))
            {
                continue;
            }

            mappings[mapping_count].virtual_address = (directory_index << PAGE_DIRECTORY_SHIFT) | (table_index << PAGE_TABLE_SHIFT);
            mappings[mapping_count].physical_frame_number = pte_get_frame_number(*pte);

            mapping_count++;
            if (mapping_count == max_mappings)
            {
                return mapping_count;
            }
        }
    }

    return mapping_count;
}