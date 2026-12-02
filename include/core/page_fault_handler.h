#ifndef PAGE_FAULT_HANDLER_H
#define PAGE_FAULT_HANDLER_H

/**
 * @brief Defines the Page Fault Handler interface.
 *
 * The Page Fault Handler is responsible for resolving page faults reported by the Memory Management Unit (MMU).
 *
 * When a virtual address references a page that is not currently mapped, the handler attempts to resolve the fault by 
 * requesting the MMU to create a mapping for the missing virtual page.
 *
 * The handler uses the MMU mapping interface, which delegates physical frame allocation and page table entry creation to the 
 * Page Table Manager.
 *
 * The Page Fault Handler is responsible for:
 * - Validating that the received translation result represents a page fault.
 * - Requesting the creation of a mapping for the missing virtual page.
 * - Reporting whether the page fault was successfully resolved.
 *
 * This implementation performs basic demand allocation by mapping a newly allocated physical frame to the missing virtual page. 
 * It does not load page contents from a backing store or implement page replacement.
 */


#include "core/mmu.h"
#include <stdbool.h>

// ************** MACROS **************

#define PAGE_FAULT_DEFAULT_FLAGS (PTE_PRESENT | PTE_READ | PTE_WRITE)


/**
 * @brief Represents the possible outcomes of a page fault handling operation.
 *
 * Distinguishes between a successfully resolved page fault and failures caused by invalid input, an uninitialized handler, 
 * an invalid fault type, or an unsuccessful mapping operation.
 */
typedef enum
{
    PAGE_FAULT_HANDLER_RESOLVED,              // The page fault was successfully resolved.
    PAGE_FAULT_HANDLER_NOT_INITIALIZED,       // The Page Fault Handler is not initialized.
    PAGE_FAULT_HANDLER_INVALID_RESULT,        // The supplied translation result is NULL.
    PAGE_FAULT_HANDLER_NOT_A_PAGE_FAULT,      // The translation result does not represent a page fault.
    PAGE_FAULT_HANDLER_MAPPING_FAILED         // The missing page could not be mapped.

} PageFaultHandlerStatus;


/**
 * @brief Represents the Page Fault Handler.
 *
 * Contains a pointer to the Memory Management Unit (MMU), which is used to create mappings for virtual pages that caused page faults.
 * The Page Fault Handler does not own the MMU.
 * The MMU must remain valid and initialized throughout the lifetime of the handler.
 */
typedef struct
{
    MMU* mmu;              // Pointer to the MMU used to resolve page faults.
    bool initialized;      // Indicates whether the handler has been initialized.

} PageFaultHandler;


/**
 * @brief Initializes the Page Fault Handler.
 *
 * Associates the handler with an existing, initialized Memory Management Unit (MMU).
 *
 * The handler does not initialize or take ownership of the MMU.
 * The referenced MMU must remain valid throughout the lifetime of the handler.
 *
 * @param handler Pointer to the PageFaultHandler instance to initialize.
 * @param mmu Pointer to an initialized MMU.
 *
 * @return true if initialization succeeds, false if:
 *         - Either input pointer is NULL.
 *         - The MMU is not initialized.
 */
bool page_fault_handler_init(PageFaultHandler* handler, MMU* mmu);


/**
 * @brief Attempts to resolve a page fault by creating a mapping for the missing virtual page.
 *
 * Validates the handler and the supplied translation result before attempting to resolve the fault.
 *
 * If the result represents a page fault, the handler requests the MMU to create a mapping for the virtual page associated with the fault.
 *
 * The MMU delegates physical frame allocation and page table entry creation to the Page Table Manager.
 * Newly mapped pages receive the default access permissions defined by the Page Fault Handler.
 * This function does not retry the original address translation.
 *
 * @param handler Pointer to an initialized PageFaultHandler.
 * @param fault Pointer to the MMU translation result that describes the fault.
 *
 * @return PAGE_FAULT_HANDLER_RESOLVED if the page fault is successfully resolved.
 *         PAGE_FAULT_HANDLER_NOT_INITIALIZED if the handler is not initialized.
 *         PAGE_FAULT_HANDLER_INVALID_RESULT if the fault parameter is NULL.
 *         PAGE_FAULT_HANDLER_NOT_A_PAGE_FAULT if the translation status is not MMU_TRANSLATION_PAGE_FAULT.
 *         PAGE_FAULT_HANDLER_MAPPING_FAILED if the MMU fails to create the mapping.
 */
PageFaultHandlerStatus page_fault_handler_handle(PageFaultHandler* handler, const MMUTranslationResult* fault);


/**
 * @brief Checks whether the Page Fault Handler is properly initialized.
 *
 * Verifies that the handler is not NULL, has been initialized, and references a valid, initialized MMU.
 *
 * @param handler Pointer to the PageFaultHandler to check.
 *
 * @return true if the handler and its referenced MMU are initialized, false otherwise.
 */
bool page_fault_handler_is_initialized(const PageFaultHandler* handler);


#endif /* PAGE_FAULT_HANDLER_H */