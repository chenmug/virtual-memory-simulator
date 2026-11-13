#include "core/virtual_address.h"


// *********** VIRTUAL ADDRESS DECODE ***********

VirtualAddressParts virtual_address_decode(uint32_t virtual_address)
{
    VirtualAddressParts vap;
    
    vap.page_offset = virtual_address & BIT_MASK(PAGE_OFFSET_BITS);

    virtual_address >>= PAGE_OFFSET_BITS;
    vap.page_table_index = virtual_address & BIT_MASK(PAGE_TABLE_INDEX_BITS);

    virtual_address >>= PAGE_TABLE_INDEX_BITS;
    vap.page_directory_index = virtual_address & BIT_MASK(PAGE_DIRECTORY_INDEX_BITS);

    return vap;
}