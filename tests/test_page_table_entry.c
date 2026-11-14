#include "unity.h"
#include "core/page_table_entry.h"

static PageTableEntry pte;

void setUp(void)
{
    pte = 0;
}

void tearDown(void)
{}


void test_create_valid_pte(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));

    TEST_ASSERT_EQUAL_UINT32(0x00005007u, pte);
}


void test_create_pte_with_invalid_frame_number(void)
{
    uint32_t frame_number = PTE_MAX_FRAME_NUMBER + 1u;
    uint32_t flags = PTE_PRESENT;

    TEST_ASSERT_FALSE(pte_create(frame_number, flags, &pte));
}


void test_create_pte_with_max_frame_number(void)
{
    uint32_t frame_number = PTE_MAX_FRAME_NUMBER;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32((PTE_MAX_FRAME_NUMBER << PTE_FRAME_SHIFT) | flags, pte);
}


void test_create_pte_without_present_flag(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(0x00005006u, pte);
    TEST_ASSERT_FALSE(pte_is_present(pte));
}


void test_create_pte_with_invalid_flags(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = 1u << 7;

    pte = 0x12345678u;

    TEST_ASSERT_FALSE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(0x12345678u, pte);
}


void test_create_pte_with_null_output(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_FALSE(pte_create(frame_number, flags, NULL));
}


void test_pte_is_present(void)
{
    pte = PTE_PRESENT;

    TEST_ASSERT_TRUE(pte_is_present(pte));
}


void test_pte_is_not_present(void)
{
    TEST_ASSERT_FALSE(pte_is_present(pte));
}


void test_pte_can_read(void)
{
    pte = PTE_READ;

    TEST_ASSERT_TRUE(pte_can_read(pte));
}


void test_pte_cannot_read(void)
{
    pte = PTE_WRITE;

    TEST_ASSERT_FALSE(pte_can_read(pte));
}


void test_pte_can_write(void)
{
    pte = PTE_WRITE;

    TEST_ASSERT_TRUE(pte_can_write(pte));
}


void test_pte_cannot_write(void)
{
    pte = PTE_READ;

    TEST_ASSERT_FALSE(pte_can_write(pte));
}


void test_pte_can_execute(void)
{
    pte = PTE_EXECUTE;

    TEST_ASSERT_TRUE(pte_can_execute(pte));
}


void test_pte_cannot_execute(void)
{
    pte = PTE_READ | PTE_WRITE;

    TEST_ASSERT_FALSE(pte_can_execute(pte));
}


void test_get_frame_number(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = PTE_PRESENT | PTE_READ | PTE_WRITE;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(5u, pte_get_frame_number(pte));
}


void test_get_zero_frame_number(void)
{
    uint32_t frame_number = 0;
    uint32_t flags = PTE_PRESENT;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(0u, pte_get_frame_number(pte));
}


void test_get_max_frame_number(void)
{
    uint32_t frame_number = PTE_MAX_FRAME_NUMBER;
    uint32_t flags = PTE_PRESENT;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(PTE_MAX_FRAME_NUMBER, pte_get_frame_number(pte));
}


void test_get_frame_number_with_all_flags(void)
{
    uint32_t frame_number = 5;
    uint32_t flags = PTE_FLAGS_MASK;

    TEST_ASSERT_TRUE(pte_create(frame_number, flags, &pte));
    TEST_ASSERT_EQUAL_UINT32(5u, pte_get_frame_number(pte));
}


int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_create_valid_pte);
    RUN_TEST(test_create_pte_with_invalid_frame_number);
    RUN_TEST(test_create_pte_with_max_frame_number);
    RUN_TEST(test_create_pte_without_present_flag);
    RUN_TEST(test_create_pte_with_invalid_flags);
    RUN_TEST(test_create_pte_with_null_output);

    RUN_TEST(test_pte_is_present);
    RUN_TEST(test_pte_is_not_present);

    RUN_TEST(test_pte_can_read);
    RUN_TEST(test_pte_cannot_read);
    RUN_TEST(test_pte_can_write);
    RUN_TEST(test_pte_cannot_write);
    RUN_TEST(test_pte_can_execute);
    RUN_TEST(test_pte_cannot_execute);

    RUN_TEST(test_get_frame_number);
    RUN_TEST(test_get_zero_frame_number);
    RUN_TEST(test_get_max_frame_number);
    RUN_TEST(test_get_frame_number_with_all_flags);

    return UNITY_END();
}