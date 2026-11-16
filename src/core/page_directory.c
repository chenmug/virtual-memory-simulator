#include "core/page_directory.h"
#include <stddef.h>  // For NULL
#include <stdlib.h>  // For calloc


// ************** PAGE DIRECTORY INIT ***************

bool page_directory_init(PageDirectory* page_directory)
{
    if (page_directory == NULL || page_directory->entries != NULL)
    {
        return false;
    }

    page_directory->entries = calloc(PAGE_DIRECTORY_ENTRIES, sizeof(*page_directory->entries));
    if (page_directory->entries == NULL)
    {
        return false;
    }

    return true;
}


// ************* PAGE DIRECTORY DESTROY *************

void page_directory_destroy(PageDirectory* page_directory)
{
    if (page_directory == NULL || page_directory->entries == NULL)
    {
        return;
    }

    for (uint32_t i = 0; i < PAGE_DIRECTORY_ENTRIES; ++i)
    {
        if (page_directory->entries[i] != NULL)
        {
            page_table_destroy(page_directory->entries[i]);
            free(page_directory->entries[i]);
            page_directory->entries[i] = NULL;
        }
    }

    free(page_directory->entries);
    page_directory->entries = NULL;
}


// ********** PAGE DIRECTORY CREATE TABLE ***********

bool page_directory_create_table(PageDirectory* page_directory, uint16_t index)
{
    if (page_directory == NULL || page_directory->entries == NULL || index >= PAGE_DIRECTORY_ENTRIES)
    {
        return false;
    }

    if (page_directory->entries[index] != NULL)
    {
        return false;
    }

    PageTable* new_table = calloc(1, sizeof(*new_table));
    if (new_table == NULL)
    {
        return false;
    }

    if (!page_table_init(new_table))
    {
        free(new_table);

        return false;
    }

    page_directory->entries[index] = new_table;

    return true;
}


// ************ PAGE DIRECTORY GET TABLE ************

PageTable* page_directory_get_table(PageDirectory* page_directory, uint16_t index)
{
    if (page_directory == NULL || page_directory->entries == NULL || index >= PAGE_DIRECTORY_ENTRIES)
    {
        return NULL;
    }

    return page_directory->entries[index];
}


// ********* PAGE DIRECTORY IS VALID INDEX ***********

bool page_directory_is_valid_index(uint16_t index)
{
    return index < PAGE_DIRECTORY_ENTRIES;
}