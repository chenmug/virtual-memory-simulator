#include "unity.h"
#include "core/page_table.h"

static PageTable pt;


void setUp(void)
{
    pt = (PageTable){0};
}

void tearDown(void)
{
    page_table_destroy(&pt);
}


void page_table_init_valid(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);
}


void page_table_init_with_NULL(void)
{
    TEST_ASSERT_FALSE(page_table_init(NULL));
    TEST_ASSERT_NULL(pt.entries);
}


void page_table_double_init(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    TEST_ASSERT_FALSE(page_table_init(&pt));
}


void page_table_init_double_init_preserves_original_entries(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));

    PageTableEntry* original_entries = pt.entries;

    TEST_ASSERT_FALSE(page_table_init(&pt));
    TEST_ASSERT_EQUAL_PTR(original_entries, pt.entries);
}


void page_table_init_entries_are_zeroed(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    PageTableEntry* entries = pt.entries;

    for (uint32_t i = 0; i < PAGE_TABLE_ENTRIES; ++i)
    {
        TEST_ASSERT_EQUAL(entries[i], 0);
    }
}


void page_table_destroy_valid(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    page_table_destroy(&pt);

    TEST_ASSERT_NULL(pt.entries);
}


void page_table_destroy_with_NULL(void)
{
    page_table_destroy(NULL);
}


void page_table_destroy_uninitialized(void)
{
    TEST_ASSERT_NULL(pt.entries);

    page_table_destroy(&pt);

    TEST_ASSERT_NULL(pt.entries);
}


void page_table_destroy_twice(void)
{
    TEST_ASSERT_TRUE(page_table_init(&pt));

    page_table_destroy(&pt);
    TEST_ASSERT_NULL(pt.entries);

    page_table_destroy(&pt);
    TEST_ASSERT_NULL(pt.entries);
}


void page_table_get_entry_first_index(void)
{
    PageTableEntry* entry;

    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    entry = page_table_get_entry(&pt, 0);

    TEST_ASSERT_NOT_NULL(entry);
    TEST_ASSERT_EQUAL_PTR(&pt.entries[0], entry);
}


void page_table_get_entry_last_index(void)
{
    PageTableEntry* entry;

    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    entry = page_table_get_entry(&pt, 1023);

    TEST_ASSERT_NOT_NULL(entry);
    TEST_ASSERT_EQUAL_PTR(&pt.entries[1023], entry);
}


void page_table_get_entry_invalid_index(void)
{
    PageTableEntry* entry;

    TEST_ASSERT_TRUE(page_table_init(&pt));
    TEST_ASSERT_NOT_NULL(pt.entries);

    entry = page_table_get_entry(&pt, 1024);

    TEST_ASSERT_NULL(entry);
    TEST_ASSERT_EQUAL_PTR(NULL, entry);
}


void page_table_get_entry_with_NULL(void)
{
    PageTableEntry* entry;

    entry = page_table_get_entry(NULL, 0);

    TEST_ASSERT_NULL(entry);
}


void page_table_get_entry_uninitialized(void)
{
    PageTableEntry* entry;

    TEST_ASSERT_NULL(pt.entries);

    entry = page_table_get_entry(&pt, 0);

    TEST_ASSERT_NULL(entry);
}


void page_table_get_entry_can_modify_entry(void)
{
    PageTableEntry* entry;

    TEST_ASSERT_TRUE(page_table_init(&pt));

    entry = page_table_get_entry(&pt, 5);
    TEST_ASSERT_NOT_NULL(entry);

    *entry = 0x12345678;

    TEST_ASSERT_EQUAL_HEX32(0x12345678, pt.entries[5]);
}


void page_table_valid_index_zero(void)
{
    TEST_ASSERT_TRUE(page_table_is_valid_index(0));
}


void page_table_valid_index_last(void)
{
    TEST_ASSERT_TRUE(page_table_is_valid_index(MAX_VALID_INDEX));
}


void page_table_invalid_index(void)
{
    TEST_ASSERT_FALSE(page_table_is_valid_index(MAX_VALID_INDEX + 1));
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(page_table_init_valid);
    RUN_TEST(page_table_init_with_NULL);
    RUN_TEST(page_table_double_init);
    RUN_TEST(page_table_init_double_init_preserves_original_entries);
    RUN_TEST(page_table_init_entries_are_zeroed);

    RUN_TEST(page_table_destroy_valid);
    RUN_TEST(page_table_destroy_with_NULL);
    RUN_TEST(page_table_destroy_uninitialized);
    RUN_TEST(page_table_destroy_twice);

    RUN_TEST(page_table_get_entry_first_index);
    RUN_TEST(page_table_get_entry_last_index);
    RUN_TEST(page_table_get_entry_invalid_index);
    RUN_TEST(page_table_get_entry_with_NULL);
    RUN_TEST(page_table_get_entry_uninitialized);
    RUN_TEST(page_table_get_entry_can_modify_entry);

    RUN_TEST(page_table_valid_index_zero);
    RUN_TEST(page_table_valid_index_last);
    RUN_TEST(page_table_invalid_index);

    return UNITY_END();
}