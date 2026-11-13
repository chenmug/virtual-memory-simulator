#include "unity.h"
#include "core/virtual_address.h"

void setUp(void)
{}

void tearDown(void)
{}


void test_decode_zero_address(void)
{
    VirtualAddressParts result = virtual_address_decode(0x00000000);

    TEST_ASSERT_EQUAL_UINT16(0, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0, result.page_offset);
}

void test_decode_max_address(void)
{
    VirtualAddressParts result = virtual_address_decode(0xFFFFFFFF);

    TEST_ASSERT_EQUAL_UINT16(0x3FF, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x3FF, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0xFFF, result.page_offset);
}

void test_decode_example_address(void)
{
    VirtualAddressParts result = virtual_address_decode(0x12345678);

    TEST_ASSERT_EQUAL_UINT16(0x048, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x345, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0x678, result.page_offset);
}

void test_decode_page_boundary(void)
{
    VirtualAddressParts result = virtual_address_decode(0x00000FFF);

    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0xFFF, result.page_offset);

    result = virtual_address_decode(0x00001000);

    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x001, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_offset);
}

void test_decode_page_table_boundary(void)
{
    VirtualAddressParts result = virtual_address_decode(0x003FFFFF);

    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x3FF, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0xFFF, result.page_offset);

    result = virtual_address_decode(0x00400000);

    TEST_ASSERT_EQUAL_UINT16(0x001, result.page_directory_index);
    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_table_index);
    TEST_ASSERT_EQUAL_UINT16(0x000, result.page_offset);
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_decode_zero_address);
    RUN_TEST(test_decode_max_address);
    RUN_TEST(test_decode_example_address);
    RUN_TEST(test_decode_page_boundary);
    RUN_TEST(test_decode_page_table_boundary);

    return UNITY_END();
}