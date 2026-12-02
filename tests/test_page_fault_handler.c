#include "unity.h"
#include "core/page_fault_handler.h"

#include <stdint.h>
#include <stddef.h>


static PhysicalMemory physical_memory;
static PageDirectory page_directory;
static PageTableManager page_table_manager;
static TLB tlb;
static MMU mmu;
static PageFaultHandler handler;


void setUp(void)
{
    physical_memory = (PhysicalMemory){0};
    page_directory = (PageDirectory){0};
    page_table_manager = (PageTableManager){0};
    tlb = (TLB){0};
    mmu = (MMU){0};
    handler = (PageFaultHandler){0};

    physical_memory_init(&physical_memory);
    page_directory_init(&page_directory);
    page_table_manager_init(&page_table_manager, &page_directory, &physical_memory);
    tlb_init(&tlb);
    mmu_init(&mmu, &page_table_manager, &tlb);
}


void tearDown(void)
{
    page_directory_destroy(&page_directory);
    physical_memory_destroy(&physical_memory);
}



void test_page_fault_handler_init_success(void)
{
    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));
    TEST_ASSERT_TRUE(page_fault_handler_is_initialized(&handler));
    TEST_ASSERT_EQUAL_PTR(&mmu, handler.mmu);
}


void test_page_fault_handler_init_with_null_handler(void)
{
    TEST_ASSERT_FALSE(page_fault_handler_init(NULL, &mmu));
}


void test_page_fault_handler_init_with_uninitialized_mmu(void)
{
    MMU uninitialized_mmu = {0};

    TEST_ASSERT_FALSE(page_fault_handler_init(&handler, &uninitialized_mmu));
}


void test_page_fault_handler_resolves_page_fault(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    MMUTranslationResult fault = {0};
    MMUTranslationResult retry = {0};

    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));

    // Trigger a page fault
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &fault));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PAGE_FAULT, fault.status);

    // Resolve the page fault
    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_RESOLVED, page_fault_handler_handle(&handler, &fault));

    // Retry the translation
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &retry));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, retry.status);
    TEST_ASSERT_TRUE(retry.success);
    TEST_ASSERT_EQUAL_UINT32(PTE_PRESENT | PTE_READ | PTE_WRITE, retry.flags);
}


void test_page_fault_handler_rejects_protection_violation(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS);
    MMUTranslationResult result = {0};

    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_NOT_A_PAGE_FAULT, page_fault_handler_handle(&handler, &result));
}


void test_page_fault_handler_rejects_non_page_fault(void)
{
    MMUTranslationResult result = {0};

    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));

    result.status = MMU_TRANSLATION_SUCCESS;

    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_NOT_A_PAGE_FAULT, page_fault_handler_handle(&handler, &result));
}


void test_page_fault_handler_rejects_null_result(void)
{
    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));
    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_INVALID_RESULT, page_fault_handler_handle(&handler, NULL));
}


void test_page_fault_handler_rejects_uninitialized_handler(void)
{
    MMUTranslationResult result = {0};
    result.status = MMU_TRANSLATION_PAGE_FAULT;

    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_NOT_INITIALIZED, page_fault_handler_handle(&handler, &result));
}


void test_page_fault_handler_fails_when_physical_memory_is_full(void)
{
    uint32_t frame_index;
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS);
    MMUTranslationResult fault = {0};
    MMUTranslationResult retry = {0};

    TEST_ASSERT_TRUE(page_fault_handler_init(&handler, &mmu));

    // Allocate all available physical frames
    for (size_t i = 0; i < FRAME_COUNT; ++i)
    {
        TEST_ASSERT_TRUE(physical_memory_allocate_frame(&physical_memory, &frame_index));
    }

    // Generate a page fault
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &fault));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PAGE_FAULT, fault.status);

    // The handler should fail because no physical frame is available
    TEST_ASSERT_EQUAL(PAGE_FAULT_HANDLER_MAPPING_FAILED, page_fault_handler_handle(&handler, &fault));

    // The virtual page should remain unmapped
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &retry));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PAGE_FAULT, retry.status);
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_page_fault_handler_init_success);
    RUN_TEST(test_page_fault_handler_init_with_null_handler);
    RUN_TEST(test_page_fault_handler_init_with_uninitialized_mmu);

    RUN_TEST(test_page_fault_handler_resolves_page_fault);
    RUN_TEST(test_page_fault_handler_rejects_protection_violation);
    RUN_TEST(test_page_fault_handler_rejects_non_page_fault);
    RUN_TEST(test_page_fault_handler_rejects_null_result);
    RUN_TEST(test_page_fault_handler_rejects_uninitialized_handler);
    RUN_TEST(test_page_fault_handler_fails_when_physical_memory_is_full);

    return UNITY_END();
}