#include "unity.h"
#include "core/tlb.h"
#include "core/page_table_entry.h"
#include <stdint.h>
#include <stddef.h>


static TLB tlb;

void setUp(void)
{
    tlb_init(&tlb);
}

void tearDown(void)
{}



void test_tlb_init_success(void)
{
    TEST_ASSERT_TRUE(tlb_init(&tlb));

    TEST_ASSERT_EQUAL_UINT64(0, tlb.access_counter);
    TEST_ASSERT_EQUAL_UINT64(0, tlb.hits);
    TEST_ASSERT_EQUAL_UINT64(0, tlb.misses);

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        TEST_ASSERT_FALSE(tlb.entries[i].valid);
    }
}


void test_tlb_init_returns_false_when_tlb_is_null(void)
{
    TEST_ASSERT_FALSE(tlb_init(NULL));
}


void test_tlb_init_resets_all_fields(void)
{
    TLB test_tlb;

    test_tlb.access_counter = 100;
    test_tlb.hits = 10;
    test_tlb.misses = 20;

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        test_tlb.entries[i].valid = true;
        test_tlb.entries[i].last_used = 50;
    }

    TEST_ASSERT_TRUE(tlb_init(&test_tlb));

    TEST_ASSERT_EQUAL_UINT64(0, test_tlb.access_counter);
    TEST_ASSERT_EQUAL_UINT64(0, test_tlb.hits);
    TEST_ASSERT_EQUAL_UINT64(0, test_tlb.misses);

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        TEST_ASSERT_FALSE(test_tlb.entries[i].valid);
        TEST_ASSERT_EQUAL_UINT64(0, test_tlb.entries[i].last_used);
    }
}


void test_tlb_clear_handles_null(void)
{
    tlb_clear(NULL);
}


void test_tlb_clear_invalidates_all_entries(void)
{
    tlb_insert(&tlb, 10, 100, PTE_PRESENT);
    tlb_insert(&tlb, 20, 200, PTE_PRESENT);

    tlb_clear(&tlb);

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        TEST_ASSERT_FALSE(tlb.entries[i].valid);
    }
}


void test_tlb_clear_preserves_statistics_and_access_counter(void)
{
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);

    tlb_lookup(&tlb, 10, &pfn, &flags);  /* Hit */
    tlb_lookup(&tlb, 20, &pfn, &flags);  /* Miss */

    uint64_t previous_hits = tlb.hits;
    uint64_t previous_misses = tlb.misses;
    uint64_t previous_counter = tlb.access_counter;

    tlb_clear(&tlb);

    TEST_ASSERT_EQUAL_UINT64(previous_hits, tlb.hits);
    TEST_ASSERT_EQUAL_UINT64(previous_misses, tlb.misses);
    TEST_ASSERT_EQUAL_UINT64(previous_counter, tlb.access_counter);

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        TEST_ASSERT_FALSE(tlb.entries[i].valid);
    }
}


void test_tlb_lookup_existing_entry(void)
{
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);

    TEST_ASSERT_TRUE(tlb_lookup(&tlb, 10, &pfn, &flags));
    TEST_ASSERT_EQUAL_UINT32(100, pfn);
    TEST_ASSERT_EQUAL_UINT32(PTE_PRESENT, flags);
}


void test_tlb_lookup_missing_entry(void)
{
    uint32_t pfn;
    uint32_t flags;

    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 99, &pfn, &flags));
    TEST_ASSERT_EQUAL_UINT64(1, tlb.misses);
    TEST_ASSERT_EQUAL_UINT64(0, tlb.hits);
}


void test_tlb_lookup_handles_null_tlb(void)
{
    uint32_t pfn;
    uint32_t flags;

    TEST_ASSERT_FALSE(tlb_lookup(NULL, 10, &pfn, &flags));
}


void test_tlb_lookup_handles_null_pfn_output(void)
{
    uint32_t flags;

    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 10, NULL, &flags));
}


void test_tlb_lookup_handles_null_flags_output(void)
{
    uint32_t pfn;

    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 10, &pfn, NULL));
}


void test_tlb_lookup_increments_hits(void)
{
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);
    tlb_lookup(&tlb, 10, &pfn, &flags);
    tlb_lookup(&tlb, 10, &pfn, &flags);

    TEST_ASSERT_EQUAL_UINT64(2, tlb.hits);
}


void test_tlb_lookup_updates_last_used(void)
{
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);

    uint64_t previous_timestamp = tlb.entries[0].last_used;

    tlb_lookup(&tlb, 10, &pfn, &flags);

    TEST_ASSERT_TRUE(tlb.entries[0].last_used > previous_timestamp);
}


void test_tlb_lookup_miss_does_not_modify_output_parameters(void)
{
    uint32_t pfn = 123;
    uint32_t flags = 456;

    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 99, &pfn, &flags));
    TEST_ASSERT_EQUAL_UINT32(123, pfn);
    TEST_ASSERT_EQUAL_UINT32(456, flags);
}


void test_tlb_lookup_fails_after_invalidation(void)
{
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);

    TEST_ASSERT_TRUE(tlb_invalidate(&tlb, 10));
    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 10, &pfn, &flags));
}


void test_tlb_insert_new_entry(void)
{
    TEST_ASSERT_TRUE(tlb_insert(&tlb, 10, 100, PTE_PRESENT));

    TEST_ASSERT_TRUE(tlb.entries[0].valid);
    TEST_ASSERT_EQUAL_UINT32(10, tlb.entries[0].virtual_page_number);
    TEST_ASSERT_EQUAL_UINT32(100, tlb.entries[0].physical_frame_number);
    TEST_ASSERT_EQUAL_UINT32(PTE_PRESENT, tlb.entries[0].flags);
}


void test_tlb_insert_handles_null_tlb(void)
{
    TEST_ASSERT_FALSE(tlb_insert(NULL, 10, 100, PTE_PRESENT));
}


void test_tlb_insert_replaces_lru_entry(void)
{
    uint32_t pfn;
    uint32_t flags;

    // Fill the TLB 
    for (uint32_t i = 0; i < TLB_CAPACITY; ++i)
    {
        TEST_ASSERT_TRUE(tlb_insert(&tlb, i, i + 100, PTE_PRESENT));
    }

    // Access the first entry to make it recently used 
    TEST_ASSERT_TRUE(tlb_lookup(&tlb, 0, &pfn, &flags));

    // Insert a new entry - TLB is full
    TEST_ASSERT_TRUE(tlb_insert(&tlb, 100, 200, PTE_PRESENT));

    // The first entry should still exist 
    TEST_ASSERT_TRUE(tlb_lookup(&tlb, 0, &pfn, &flags));

    // The second entry should have been replaced 
    TEST_ASSERT_FALSE(tlb_lookup(&tlb, 1, &pfn, &flags));

    // The new entry should exist 
    TEST_ASSERT_TRUE(tlb_lookup(&tlb, 100, &pfn, &flags));
}


void test_tlb_insert_rejects_invalid_flags(void)
{
    TEST_ASSERT_FALSE(tlb_insert(&tlb, 10, 100, 0));
    TEST_ASSERT_EQUAL_UINT64(0, tlb.access_counter);
    TEST_ASSERT_FALSE(tlb.entries[0].valid);
}


void test_tlb_insert_rejects_invalid_frame_number(void)
{
    uint32_t invalid_frame_number = PTE_MAX_FRAME_NUMBER + 1u;

    TEST_ASSERT_FALSE(tlb_insert(&tlb, 10, invalid_frame_number, PTE_PRESENT));
    TEST_ASSERT_EQUAL_UINT64(0, tlb.access_counter);
    TEST_ASSERT_FALSE(tlb.entries[0].valid);
}


void test_tlb_insert_updates_existing_entry(void)
{
    tlb_insert(&tlb, 10, 100, PTE_PRESENT);
    tlb_insert(&tlb, 10, 200, PTE_PRESENT | PTE_READ);

    TEST_ASSERT_EQUAL_UINT32(10, tlb.entries[0].virtual_page_number);
    TEST_ASSERT_EQUAL_UINT32(200, tlb.entries[0].physical_frame_number);
    TEST_ASSERT_EQUAL_UINT32(PTE_PRESENT | PTE_READ, tlb.entries[0].flags);

    size_t valid_entries = 0;

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        if (tlb.entries[i].valid)
        {
            valid_entries++;
        }
    }

    TEST_ASSERT_EQUAL_UINT32(1, valid_entries);
}


void test_tlb_insert_reuses_invalidated_entry(void)
{
    TEST_ASSERT_TRUE(tlb_insert(&tlb, 10, 100, PTE_PRESENT));
    TEST_ASSERT_TRUE(tlb_invalidate(&tlb, 10));

    TEST_ASSERT_TRUE(tlb_insert(&tlb, 20, 200, PTE_PRESENT));
    TEST_ASSERT_TRUE(tlb.entries[0].valid);
    TEST_ASSERT_EQUAL_UINT32(20, tlb.entries[0].virtual_page_number);
    TEST_ASSERT_EQUAL_UINT32(200, tlb.entries[0].physical_frame_number);

    size_t valid_entries = 0;

    for (size_t i = 0; i < TLB_CAPACITY; ++i)
    {
        if (tlb.entries[i].valid)
        {
            valid_entries++;
        }
    }

    TEST_ASSERT_EQUAL_UINT32(1, valid_entries);
}


void test_tlb_invalidate_existing_entry(void)
{
    tlb_insert(&tlb, 10, 100, PTE_PRESENT);

    TEST_ASSERT_TRUE(tlb_invalidate(&tlb, 10));
    TEST_ASSERT_FALSE(tlb.entries[0].valid);
}


void test_tlb_invalidate_missing_entry(void)
{
    TEST_ASSERT_FALSE(tlb_invalidate(&tlb, 99));
}


void test_tlb_invalidate_handles_null_tlb(void)
{
    TEST_ASSERT_FALSE(tlb_invalidate(NULL, 10));
}


void test_tlb_get_stats_returns_correct_values(void)
{
    TLBStats stats;
    uint32_t pfn;
    uint32_t flags;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);
    tlb_lookup(&tlb, 10, &pfn, &flags);  // Hit
    tlb_lookup(&tlb, 20, &pfn, &flags);  // Miss

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(1, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(1, stats.misses);
}


void test_tlb_get_stats_handles_null(void)
{
    TLBStats stats;

    TEST_ASSERT_FALSE(tlb_get_stats(NULL, &stats));
    TEST_ASSERT_FALSE(tlb_get_stats(&tlb, NULL));
}


void test_tlb_reset_stats(void)
{
    uint32_t pfn;
    uint32_t flags;

    TLBStats stats;

    tlb_insert(&tlb, 10, 100, PTE_PRESENT);
    tlb_lookup(&tlb, 10, &pfn, &flags);
    tlb_lookup(&tlb, 20, &pfn, &flags);
    tlb_reset_stats(&tlb);

    TEST_ASSERT_TRUE(tlb_get_stats(&tlb, &stats));
    TEST_ASSERT_EQUAL_UINT64(0, stats.hits);
    TEST_ASSERT_EQUAL_UINT64(0, stats.misses);
}


void test_tlb_is_initialized_succsess(void)
{
    TEST_ASSERT_TRUE(tlb_init(&tlb));
    TEST_ASSERT_TRUE(tlb_is_initialized(&tlb));
    TEST_ASSERT_TRUE(tlb.initialized);
}


void test_tlb_is_initialized_with_null(void)
{
    TEST_ASSERT_FALSE(tlb_is_initialized(NULL));
}


void test_tlb_is_initialized_before_init(void)
{
    TLB local_tlb = {0};

    TEST_ASSERT_FALSE(tlb_is_initialized(&local_tlb));
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_tlb_init_success);
    RUN_TEST(test_tlb_init_returns_false_when_tlb_is_null);
    RUN_TEST(test_tlb_init_resets_all_fields);

    RUN_TEST(test_tlb_clear_handles_null);
    RUN_TEST(test_tlb_clear_invalidates_all_entries);
    RUN_TEST(test_tlb_clear_preserves_statistics_and_access_counter);

    RUN_TEST(test_tlb_lookup_existing_entry);
    RUN_TEST(test_tlb_lookup_missing_entry);
    RUN_TEST(test_tlb_lookup_handles_null_tlb);
    RUN_TEST(test_tlb_lookup_handles_null_pfn_output);
    RUN_TEST(test_tlb_lookup_handles_null_flags_output);
    RUN_TEST(test_tlb_lookup_increments_hits);
    RUN_TEST(test_tlb_lookup_updates_last_used);
    RUN_TEST(test_tlb_lookup_miss_does_not_modify_output_parameters);
    RUN_TEST(test_tlb_lookup_fails_after_invalidation);

    RUN_TEST(test_tlb_insert_new_entry);
    RUN_TEST(test_tlb_insert_handles_null_tlb);
    RUN_TEST(test_tlb_insert_rejects_invalid_flags);
    RUN_TEST(test_tlb_insert_rejects_invalid_frame_number);
    RUN_TEST(test_tlb_insert_updates_existing_entry);
    RUN_TEST(test_tlb_insert_reuses_invalidated_entry);
    RUN_TEST(test_tlb_insert_replaces_lru_entry);

    RUN_TEST(test_tlb_invalidate_existing_entry);
    RUN_TEST(test_tlb_invalidate_missing_entry);
    RUN_TEST(test_tlb_invalidate_handles_null_tlb);

    RUN_TEST(test_tlb_get_stats_returns_correct_values);
    RUN_TEST(test_tlb_get_stats_handles_null);
    RUN_TEST(test_tlb_reset_stats);

    RUN_TEST(test_tlb_is_initialized_succsess);
    RUN_TEST(test_tlb_is_initialized_with_null);
    RUN_TEST(test_tlb_is_initialized_before_init);

    return UNITY_END();
}