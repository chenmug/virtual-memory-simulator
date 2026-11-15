#include "core/page_table.h"
#include <stddef.h>  // For NULL
#include <stdlib.h>  // For calloc


// ************** PAGE TABLE INIT ***************

bool page_table_init(PageTable* page_table)
{
    if (page_table == NULL || page_table->entries != NULL)
    {
        return false;
    }

    page_table->entries = calloc(PAGE_TABLE_ENTRIES, sizeof(PageTableEntry));
    if (page_table->entries == NULL)
    {
        return false;
    }

    return true;
}


// ************ PAGE TABLE DESTROY *************

void page_table_destroy(PageTable* page_table)
{
    if (page_table == NULL || page_table->entries == NULL)
    {
        return;
    }

    free(page_table->entries);
    page_table->entries = NULL;
}


// ********** PAGE TABLE IS GET ENTRY ***********

PageTableEntry* page_table_get_entry(PageTable* page_table, uint16_t index)
{
    if (page_table == NULL || page_table->entries == NULL || index > MAX_VALID_INDEX)
    {
        return NULL;
    }
    
    return &page_table->entries[index];
}


// ********* PAGE TABLE IS VALID INDEX **********

bool page_table_is_valid_index(uint16_t index)
{
    return index <= MAX_VALID_INDEX;
}