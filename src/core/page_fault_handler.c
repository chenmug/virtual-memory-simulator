#include "core/page_fault_handler.h"
#include "core/page_table_entry.h"
#include <stddef.h>  // For NULL


// ********** PAGE FAULT HANDLER INIT ***********

bool page_fault_handler_init(PageFaultHandler* handler, MMU* mmu)
{
    if (handler == NULL || mmu == NULL || !mmu_is_initialized(mmu))
    {
        return false;
    }

    handler->mmu = mmu;
    handler->initialized = true;

    return true;
}


// ********* PAGE FAULT HANDLER HANDLE **********

PageFaultHandlerStatus page_fault_handler_handle(PageFaultHandler* handler, const MMUTranslationResult* fault)
{
    if (!page_fault_handler_is_initialized(handler))
    {
        return PAGE_FAULT_HANDLER_NOT_INITIALIZED;
    }

    if (fault == NULL)
    {
        return PAGE_FAULT_HANDLER_INVALID_RESULT;
    }

    if (fault->status != MMU_TRANSLATION_PAGE_FAULT)
    {
        return PAGE_FAULT_HANDLER_NOT_A_PAGE_FAULT;
    }

    if (!mmu_map_page(handler->mmu, fault->virtual_address, PAGE_FAULT_DEFAULT_FLAGS))
    {
        return PAGE_FAULT_HANDLER_MAPPING_FAILED;
    }

    return PAGE_FAULT_HANDLER_RESOLVED;
}


// ********* PAGE FAULT IS INITIALIZED **********

bool page_fault_handler_is_initialized(const PageFaultHandler* handler)
{
    return handler != NULL && handler->initialized && mmu_is_initialized(handler->mmu);
}