#include "unity.h"
#include "core/mmu.h"

#include <stdint.h>
#include <stddef.h>


static PhysicalMemory physical_memory;
static PageDirectory page_directory;
static PageTableManager page_table_manager;
static TLB tlb;
static MMU mmu;


void setUp(void)
{
    physical_memory = (PhysicalMemory){0};
    page_directory = (PageDirectory){0};
    page_table_manager = (PageTableManager){0};
    tlb = (TLB){0};
    mmu = (MMU){0};

    physical_memory_init(&physical_memory);
    page_directory_init(&page_directory);
    page_table_manager_init(&page_table_manager, &page_directory, &physical_memory);
    tlb_init(&tlb);
}

void tearDown(void)
{
    page_directory_destroy(&page_directory);
    physical_memory_destroy(&physical_memory);
}



void test_mmu_init_success(void)
{
    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_is_initialized(&mmu));
    TEST_ASSERT_EQUAL_PTR(&page_table_manager, mmu.page_table_manager);
    TEST_ASSERT_EQUAL_PTR(&tlb, mmu.tlb);
}


void test_mmu_init_with_null_mmu(void)
{
    TEST_ASSERT_FALSE(mmu_init(NULL, &page_table_manager, &tlb));
}


void test_mmu_init_with_null_page_table_manager(void)
{
    TEST_ASSERT_FALSE(mmu_init(&mmu, NULL, &tlb));
}


void test_mmu_init_with_null_tlb(void)
{
    TEST_ASSERT_FALSE(mmu_init(&mmu, &page_table_manager, NULL));
}


void test_mmu_init_with_uninitialized_page_table_manager(void)
{
    PageTableManager uninitialized_manager = {0};

    TEST_ASSERT_FALSE(mmu_init(&mmu, &uninitialized_manager, &tlb));
}


void test_mmu_init_with_uninitialized_tlb(void)
{
    TLB uninitialized_tlb = {0};

    TEST_ASSERT_FALSE(mmu_init(&mmu, &page_table_manager, &uninitialized_tlb));
}


void test_mmu_is_initialized_before_init(void)
{
    MMU uninitialized_mmu = {0};

    TEST_ASSERT_FALSE(mmu_is_initialized(&uninitialized_mmu));
}


void test_mmu_is_initialized_after_successful_init(void)
{
    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_is_initialized(&mmu));
}


void test_mmu_is_initialized_with_null(void)
{
    TEST_ASSERT_FALSE(mmu_is_initialized(NULL));
}


void test_mmu_translate_info_tlb_hit(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t expected_pfn = 12u;
    uint32_t expected_flags = PTE_PRESENT | PTE_READ | PTE_WRITE;
    uint32_t expected_physical_address = (expected_pfn * PAGE_SIZE) + 0x123u;

    MMUTranslationResult result;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(tlb_insert(&tlb, 5u, expected_pfn, expected_flags));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));

    TEST_ASSERT_TRUE(result.success);
    TEST_ASSERT_TRUE(result.tlb_hit);
    TEST_ASSERT_FALSE(result.page_table_walk);
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, result.status);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_READ, result.access_type);

    TEST_ASSERT_EQUAL_UINT32(virtual_address, result.virtual_address);
    TEST_ASSERT_EQUAL_UINT32(expected_physical_address, result.physical_address);
    TEST_ASSERT_EQUAL_UINT32(expected_pfn, result.physical_frame_number);
    TEST_ASSERT_EQUAL_UINT32(expected_flags, result.flags);

    TEST_ASSERT_EQUAL_UINT16(5u, result.address_parts.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0x123u, result.address_parts.page_offset);
}


void test_mmu_translate_info_tlb_miss(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t expected_flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    MMUTranslationResult result;
    TLBStats stats;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, expected_flags));

    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));

    TEST_ASSERT_TRUE(result.success);
    TEST_ASSERT_FALSE(result.tlb_hit);
    TEST_ASSERT_TRUE(result.page_table_walk);
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, result.status);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_READ, result.access_type);

    TEST_ASSERT_EQUAL_UINT32(virtual_address, result.virtual_address);
    TEST_ASSERT_EQUAL_UINT32(expected_flags, result.flags);
    TEST_ASSERT_EQUAL_UINT32(0x123u, result.address_parts.page_offset);
    TEST_ASSERT_EQUAL_UINT32(result.physical_frame_number * PAGE_SIZE + 0x123u, result.physical_address);

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(0u, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(1u, stats.misses);
}


void test_mmu_translate_info_unmapped_page(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;

    MMUTranslationResult result;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // Initialize the result with non-zero values.
    result.virtual_address = 0xFFFFFFFFu;
    result.physical_address = 0xFFFFFFFFu;
    result.physical_frame_number = 0xFFFFFFFFu;
    result.flags = 0xFFFFFFFFu;
    result.tlb_hit = true;
    result.page_table_walk = false;
    result.success = true;

    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_FALSE(result.tlb_hit);
    TEST_ASSERT_TRUE(result.page_table_walk);
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PAGE_FAULT, result.status);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_READ, result.access_type);

    TEST_ASSERT_EQUAL_UINT32(virtual_address, result.virtual_address);
    TEST_ASSERT_EQUAL_UINT32(0u, result.physical_address);
    TEST_ASSERT_EQUAL_UINT32(0u, result.physical_frame_number);
    TEST_ASSERT_EQUAL_UINT32(0u, result.flags);
}


void test_mmu_translate_info_with_null_result(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, NULL));
}


void test_mmu_translate_info_before_init(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    MMUTranslationResult result = {0};

    TEST_ASSERT_FALSE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));
}


void test_mmu_translate_info_allowed_access_types(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    MMUTranslationResult result;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // READ permission
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, result.status);
    TEST_ASSERT_TRUE(result.success);

    // WRITE permission
    virtual_address += PAGE_SIZE;

    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_WRITE));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, result.status);
    TEST_ASSERT_TRUE(result.success);

    // EXECUTE permission
    virtual_address += PAGE_SIZE;

    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_EXECUTE));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_EXECUTE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_SUCCESS, result.status);
    TEST_ASSERT_TRUE(result.success);
}


void test_mmu_translate_info_protection_violation(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    MMUTranslationResult result;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // READ-only page: WRITE should be denied.
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_WRITE, result.access_type);
    
    // WRITE-only page: READ should be denied.
    virtual_address += PAGE_SIZE;

    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_WRITE));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_READ, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_READ, result.access_type);

    // READ-only page: EXECUTE should be denied.
    virtual_address += PAGE_SIZE;

    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_EXECUTE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_EXECUTE, result.access_type);
}


void test_mmu_translate_info_protection_violation_tlb_hit(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    MMUTranslationResult result;
    TLBStats stats;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // Map a READ-only page
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));

    // First attempt: TLB Miss + Page Table Walk
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_WRITE, result.access_type);
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_FALSE(result.tlb_hit);
    TEST_ASSERT_TRUE(result.page_table_walk);

    // Second attempt: TLB Hit, but access should still be denied
    TEST_ASSERT_TRUE(mmu_translate_info(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &result));
    TEST_ASSERT_EQUAL(MMU_TRANSLATION_PROTECTION_VIOLATION, result.status);
    TEST_ASSERT_EQUAL(MEMORY_ACCESS_WRITE, result.access_type);
    TEST_ASSERT_FALSE(result.success);
    TEST_ASSERT_TRUE(result.tlb_hit);
    TEST_ASSERT_FALSE(result.page_table_walk);

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(1u, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(1u, stats.misses);
}


void test_mmu_translate_info_invalid_access_type(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    MMUTranslationResult result;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate_info(&mmu, virtual_address, (MemoryAccessType)99, &result));
}


void test_mmu_translate_tlb_hit(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t expected_physical_address = (12u * PAGE_SIZE) + 0x123u;
    uint32_t expected_flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TLBStats stats;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(tlb_insert(&tlb, 5u, 12u, expected_flags));
    TEST_ASSERT_TRUE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &flags));

    TEST_ASSERT_EQUAL_UINT32(expected_physical_address, physical_address);
    TEST_ASSERT_EQUAL_UINT32(expected_flags, flags);

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(1u, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(0u, stats.misses);
}


void test_mmu_translate_tlb_miss(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t expected_flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TLBStats stats;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // Create a page mapping
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, expected_flags));

    // First translation: TLB Miss, followed by a page table walk
    TEST_ASSERT_TRUE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &flags));

    TEST_ASSERT_EQUAL_UINT32(virtual_address & BIT_MASK(PAGE_OFFSET_BITS), physical_address & BIT_MASK(PAGE_OFFSET_BITS));
    TEST_ASSERT_EQUAL_UINT32(expected_flags, flags);

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(0u, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(1u, stats.misses);

    // Second translation: should be a TLB Hit
    physical_address = 0;
    flags = 0;

    TEST_ASSERT_TRUE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &flags));
    TEST_ASSERT_EQUAL_UINT32(expected_flags, flags);
    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(1u, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(1u, stats.misses);
}


void test_mmu_translate_unmapped_page(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &flags));
}


void test_mmu_translate_with_null_physical_address(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, NULL, &flags));
}


void test_mmu_translate_with_null_flags(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t physical_address = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, NULL));
}


void test_mmu_translate_before_init(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &flags));
}


void test_mmu_translate_protection_violation(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t physical_address = 0xAAAAAAAAu;
    uint32_t flags = 0xBBBBBBBBu;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));

    // Map a READ-only page
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, PTE_PRESENT | PTE_READ));

    // Attempt a WRITE access, which should be denied
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_WRITE, &physical_address, &flags));

    // Output parameters should remain unchanged
    TEST_ASSERT_EQUAL_UINT32(0xAAAAAAAAu, physical_address);
    TEST_ASSERT_EQUAL_UINT32(0xBBBBBBBBu, flags);
}


void test_mmu_translate_invalid_access_type(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t physical_address = 0xAAAAAAAAu;
    uint32_t flags = 0xBBBBBBBBu;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, (MemoryAccessType)99, &physical_address, &flags));
    TEST_ASSERT_EQUAL_UINT32(0xAAAAAAAAu, physical_address);
    TEST_ASSERT_EQUAL_UINT32(0xBBBBBBBBu, flags);
}


void test_mmu_map_page_success(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, flags));

    // Verify that the page can now be translated.
    uint32_t physical_address = 0;
    uint32_t translated_flags = 0;

    TEST_ASSERT_TRUE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &translated_flags));
    TEST_ASSERT_EQUAL_UINT32(flags, translated_flags);
}


void test_mmu_map_page_already_mapped(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, flags));
    TEST_ASSERT_FALSE(mmu_map_page(&mmu, virtual_address, flags));
}


void test_mmu_map_page_invalidates_tlb_entry(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t vpn = 5u;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t pfn = 12u;
    uint32_t translated_pfn = 0;
    uint32_t translated_flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(tlb_insert(&tlb, vpn, pfn, flags));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, flags));
    TEST_ASSERT_FALSE(tlb_lookup(&tlb, vpn, &translated_pfn, &translated_flags));
}


void test_mmu_map_page_before_init(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t flags = PTE_PRESENT | PTE_READ;

    TEST_ASSERT_FALSE(mmu_map_page(&mmu, virtual_address, flags));
}


void test_mmu_unmap_page_success(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t physical_address = 0;
    uint32_t translated_flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, flags));
    TEST_ASSERT_TRUE(mmu_unmap_page(&mmu, virtual_address));
    TEST_ASSERT_FALSE(mmu_translate(&mmu, virtual_address, MEMORY_ACCESS_READ, &physical_address, &translated_flags));
}


void test_mmu_unmap_page_not_mapped(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_FALSE(mmu_unmap_page(&mmu, virtual_address));
}


void test_mmu_unmap_page_invalidates_tlb_entry(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;
    uint32_t vpn = 5u;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t pfn = 12u;
    uint32_t translated_pfn = 0;
    uint32_t translated_flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(mmu_map_page(&mmu, virtual_address, flags));
    TEST_ASSERT_TRUE(tlb_insert(&tlb, vpn, pfn, flags));
    TEST_ASSERT_TRUE(mmu_unmap_page(&mmu, virtual_address));
    TEST_ASSERT_FALSE(tlb_lookup(&tlb, vpn, &translated_pfn, &translated_flags));
}


void test_mmu_unmap_page_before_init(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;

    TEST_ASSERT_FALSE(mmu_unmap_page(&mmu, virtual_address));
}


void test_mmu_invalidate_success(void)
{
    uint32_t virtual_address = (5u << PAGE_OFFSET_BITS) | 0x123u;
    uint32_t vpn = 5u;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    uint32_t pfn = 12u;
    uint32_t translated_pfn = 0;
    uint32_t translated_flags = 0;

    TEST_ASSERT_TRUE(mmu_init(&mmu, &page_table_manager, &tlb));
    TEST_ASSERT_TRUE(tlb_insert(&tlb, vpn, pfn, flags));
    TEST_ASSERT_TRUE(mmu_invalidate(&mmu, virtual_address));
    TEST_ASSERT_FALSE(tlb_lookup(&tlb, vpn, &translated_pfn, &translated_flags));
}


void test_mmu_invalidate_before_init(void)
{
    uint32_t virtual_address = 5u << PAGE_OFFSET_BITS;

    TEST_ASSERT_FALSE(mmu_invalidate(&mmu, virtual_address));
}



int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_mmu_init_success);
    RUN_TEST(test_mmu_init_with_null_mmu);
    RUN_TEST(test_mmu_init_with_null_page_table_manager);
    RUN_TEST(test_mmu_init_with_null_tlb);
    RUN_TEST(test_mmu_init_with_uninitialized_page_table_manager);
    RUN_TEST(test_mmu_init_with_uninitialized_tlb);

    RUN_TEST(test_mmu_is_initialized_before_init);
    RUN_TEST(test_mmu_is_initialized_after_successful_init);
    RUN_TEST(test_mmu_is_initialized_with_null);

    RUN_TEST(test_mmu_translate_info_tlb_hit);
    RUN_TEST(test_mmu_translate_info_tlb_miss);
    RUN_TEST(test_mmu_translate_info_unmapped_page);
    RUN_TEST(test_mmu_translate_info_with_null_result);
    RUN_TEST(test_mmu_translate_info_before_init);
    RUN_TEST(test_mmu_translate_info_allowed_access_types);
    RUN_TEST(test_mmu_translate_info_protection_violation);
    RUN_TEST(test_mmu_translate_info_protection_violation_tlb_hit);
    RUN_TEST(test_mmu_translate_info_invalid_access_type);

    RUN_TEST(test_mmu_translate_tlb_hit);
    RUN_TEST(test_mmu_translate_tlb_miss);
    RUN_TEST(test_mmu_translate_unmapped_page);
    RUN_TEST(test_mmu_translate_with_null_physical_address);
    RUN_TEST(test_mmu_translate_with_null_flags);
    RUN_TEST(test_mmu_translate_before_init);
    RUN_TEST(test_mmu_translate_protection_violation);
    RUN_TEST(test_mmu_translate_invalid_access_type);

    RUN_TEST(test_mmu_map_page_success);
    RUN_TEST(test_mmu_map_page_already_mapped);
    RUN_TEST(test_mmu_map_page_invalidates_tlb_entry);
    RUN_TEST(test_mmu_map_page_before_init);

    RUN_TEST(test_mmu_unmap_page_success);
    RUN_TEST(test_mmu_unmap_page_not_mapped);
    RUN_TEST(test_mmu_unmap_page_invalidates_tlb_entry);
    RUN_TEST(test_mmu_unmap_page_before_init);

    RUN_TEST(test_mmu_invalidate_success);
    RUN_TEST(test_mmu_invalidate_before_init);

    return UNITY_END();
}