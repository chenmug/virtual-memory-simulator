#include "unity.h"
#include "core/page_directory.h"
#include <stdint.h>  // For uint32_t

static PageDirectory directory;


void setUp(void)
{
    directory = (PageDirectory){0};
}


void tearDown(void)
{
    page_directory_destroy(&directory);
}


void test_init_success(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_NOT_NULL(directory.entries);
}


void test_init_null(void)
{
    TEST_ASSERT_FALSE(page_directory_init(NULL));
}


void test_init_twice_fails(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_FALSE(page_directory_init(&directory));
}


void test_init_twice_preserves_original_entries(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));

    PageTable** original_entries = directory.entries;

    TEST_ASSERT_FALSE(page_directory_init(&directory));
    TEST_ASSERT_EQUAL_PTR(original_entries, directory.entries);
}


void test_init_entries_are_null(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));

    for (uint32_t i = 0; i < PAGE_DIRECTORY_ENTRIES; ++i)
    {
        TEST_ASSERT_NULL(directory.entries[i]);
    }
}


void test_destroy_success(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));

    page_directory_destroy(&directory);
    TEST_ASSERT_NULL(directory.entries);
}


void test_destroy_null(void)
{
    page_directory_destroy(NULL);
}


void test_destroy_uninitialized(void)
{
    page_directory_destroy(&directory);

    TEST_ASSERT_NULL(directory.entries);
}


void test_destroy_twice(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));

    page_directory_destroy(&directory);
    page_directory_destroy(&directory);

    TEST_ASSERT_NULL(directory.entries);
}


void test_destroy_releases_allocated_page_tables(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 0));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 5));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 1023));

    page_directory_destroy(&directory);
    TEST_ASSERT_NULL(directory.entries);
}


void test_create_table_success(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 5));
    TEST_ASSERT_NOT_NULL(directory.entries[5]);
}


void test_create_table_null_directory(void)
{
    TEST_ASSERT_FALSE(page_directory_create_table(NULL, 5));
}


void test_create_table_uninitialized_directory(void)
{
    TEST_ASSERT_FALSE(page_directory_create_table(&directory, 5));
}


void test_create_table_invalid_index(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_FALSE(page_directory_create_table(&directory, PAGE_DIRECTORY_ENTRIES));
}


void test_create_table_already_exists(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 5));

    PageTable* original_table = directory.entries[5];

    TEST_ASSERT_FALSE(page_directory_create_table(&directory, 5));
    TEST_ASSERT_EQUAL_PTR(original_table, directory.entries[5]);
}


void test_create_table_entries_are_initialized(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 5));

    PageTable* table = directory.entries[5];

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(table->entries);

    for (uint32_t i = 0; i < PAGE_TABLE_ENTRIES; ++i)
    {
        TEST_ASSERT_EQUAL_UINT32(0, table->entries[i]);
    }
}


void test_create_table_first_and_last_indices(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 0));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, PAGE_DIRECTORY_ENTRIES - 1));
    TEST_ASSERT_NOT_NULL(directory.entries[0]);
    TEST_ASSERT_NOT_NULL(directory.entries[PAGE_DIRECTORY_ENTRIES - 1]);
}


void test_get_table_success(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 5));

    PageTable* table = page_directory_get_table(&directory, 5);

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_EQUAL_PTR(directory.entries[5], table);
}


void test_get_table_empty_entry_returns_null(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_NULL(page_directory_get_table(&directory, 5));
}


void test_get_table_null_directory(void)
{
    TEST_ASSERT_NULL(page_directory_get_table(NULL, 5));
}


void test_get_table_uninitialized_directory(void)
{
    TEST_ASSERT_NULL(page_directory_get_table(&directory, 5));
}


void test_get_table_invalid_index(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_NULL(page_directory_get_table(&directory, PAGE_DIRECTORY_ENTRIES));
}


void test_get_table_first_and_last_indices(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&directory));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, 0));
    TEST_ASSERT_TRUE(page_directory_create_table(&directory, PAGE_DIRECTORY_ENTRIES - 1));
    TEST_ASSERT_NOT_NULL(page_directory_get_table(&directory, 0));
    TEST_ASSERT_NOT_NULL(page_directory_get_table(&directory, PAGE_DIRECTORY_ENTRIES - 1));
}


void test_is_valid_index_zero(void)
{
    TEST_ASSERT_TRUE(page_directory_is_valid_index(0));
}


void test_is_valid_index_last(void)
{
    TEST_ASSERT_TRUE(page_directory_is_valid_index(PAGE_DIRECTORY_ENTRIES - 1));
}


void test_is_valid_index_out_of_range(void)
{
    TEST_ASSERT_FALSE(page_directory_is_valid_index(PAGE_DIRECTORY_ENTRIES));
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_init_success);
    RUN_TEST(test_init_null);
    RUN_TEST(test_init_twice_fails);
    RUN_TEST(test_init_twice_preserves_original_entries);
    RUN_TEST(test_init_entries_are_null);

    RUN_TEST(test_destroy_success);
    RUN_TEST(test_destroy_null);
    RUN_TEST(test_destroy_uninitialized);
    RUN_TEST(test_destroy_twice);
    RUN_TEST(test_destroy_releases_allocated_page_tables);

    RUN_TEST(test_create_table_success);
    RUN_TEST(test_create_table_null_directory);
    RUN_TEST(test_create_table_uninitialized_directory);
    RUN_TEST(test_create_table_invalid_index);
    RUN_TEST(test_create_table_already_exists);
    RUN_TEST(test_create_table_entries_are_initialized);
    RUN_TEST(test_create_table_first_and_last_indices);

    RUN_TEST(test_get_table_success);
    RUN_TEST(test_get_table_empty_entry_returns_null);
    RUN_TEST(test_get_table_null_directory);
    RUN_TEST(test_get_table_uninitialized_directory);
    RUN_TEST(test_get_table_invalid_index);
    RUN_TEST(test_get_table_first_and_last_indices);

    RUN_TEST(test_is_valid_index_zero);
    RUN_TEST(test_is_valid_index_last);
    RUN_TEST(test_is_valid_index_out_of_range);

    return UNITY_END();
}