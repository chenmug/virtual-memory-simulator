#include "unity.h"
#include "core/physical_memory.h"


static PhysicalMemory pm;
static PhysicalMemoryStats stats;

void setUp(void)
{
    pm = (PhysicalMemory){0};
    stats = (PhysicalMemoryStats){0};
}

void tearDown(void)
{ 
    physical_memory_destroy(&pm);
}


void test_physical_memory_init(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_NOT_NULL(pm.memory);
    TEST_ASSERT_NOT_NULL(pm.frame_bitmap);

    for (uint32_t i = 0; i < FRAME_COUNT; i++)
    {
        TEST_ASSERT_FALSE(pm.frame_bitmap[i]);
    }
}


void test_init_null_memory(void)
{
    TEST_ASSERT_FALSE(physical_memory_init(NULL));
}


void test_allocate_first_frame(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_EQUAL_UINT32(0, frame_index);

    TEST_ASSERT_TRUE(pm.frame_bitmap[0]);
}


void test_allocate_multiple_frames(void)
{
    uint32_t frame_idx1;
    uint32_t frame_idx2;
    uint32_t frame_idx3;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_idx1));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_idx2));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_idx3));

    TEST_ASSERT_EQUAL_UINT32(0, frame_idx1);
    TEST_ASSERT_EQUAL_UINT32(1, frame_idx2);
    TEST_ASSERT_EQUAL_UINT32(2, frame_idx3);
}


void test_allocate_all_frames(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    for (uint32_t i = 0; i < FRAME_COUNT; ++i)
    {
        TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
        TEST_ASSERT_EQUAL_UINT32(i, frame_index);
    }

    TEST_ASSERT_FALSE(physical_memory_allocate_frame(&pm, &frame_index));
}


void test_allocate_frame_null_output(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_FALSE(physical_memory_allocate_frame(&pm, NULL));
}


void test_free_first_frame(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_EQUAL_UINT32(0, frame_index);
    TEST_ASSERT_TRUE(pm.frame_bitmap[frame_index]);

    TEST_ASSERT_TRUE(physical_memory_free_frame(&pm, frame_index));
    TEST_ASSERT_FALSE(pm.frame_bitmap[frame_index]);
}


void test_free_frame_twice(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_EQUAL_UINT32(0, frame_index);
    TEST_ASSERT_TRUE(pm.frame_bitmap[frame_index]);

    TEST_ASSERT_TRUE(physical_memory_free_frame(&pm, frame_index));
    TEST_ASSERT_FALSE(pm.frame_bitmap[frame_index]);

    TEST_ASSERT_FALSE(physical_memory_free_frame(&pm, 0));
}


void test_free_frame_out_of_range(void)
{
    uint32_t frame_index = FRAME_COUNT;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_FALSE(physical_memory_free_frame(&pm, frame_index));
}


void test_free_unallocated_frame(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_FALSE(physical_memory_free_frame(&pm, 0));
}


void test_reallocate_freed_frame(void)
{
    uint32_t first_frame;
    uint32_t second_frame;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &first_frame));
    TEST_ASSERT_EQUAL_UINT32(0, first_frame);

    TEST_ASSERT_TRUE(physical_memory_free_frame(&pm, first_frame));
    TEST_ASSERT_FALSE(pm.frame_bitmap[first_frame]);

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &second_frame));

    TEST_ASSERT_EQUAL_UINT32(first_frame, second_frame);
    TEST_ASSERT_TRUE(pm.frame_bitmap[second_frame]);
}


void test_free_frame_null_memory(void)
{
    TEST_ASSERT_FALSE(physical_memory_free_frame(NULL, 0));
}


void test_get_ptr_correct_address(void)
{
    uint32_t frame_index;
    uint32_t offset = 100;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_EQUAL_UINT32(0, frame_index);
    TEST_ASSERT_TRUE(pm.frame_bitmap[frame_index]);

    uint8_t* ptr = physical_memory_get_ptr(&pm, frame_index, offset);
    uint8_t* expected = pm.memory + (frame_index * FRAME_SIZE) + offset;

    TEST_ASSERT_NOT_NULL(ptr);
    TEST_ASSERT_TRUE(ptr == expected);
}


void test_get_ptr_illegal_offset(void)
{
    uint32_t frame_index;
    uint32_t offset = FRAME_SIZE;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_EQUAL_UINT32(0, frame_index);
    TEST_ASSERT_TRUE(pm.frame_bitmap[frame_index]);

    uint8_t* ptr = physical_memory_get_ptr(&pm, frame_index, offset);

    TEST_ASSERT_NULL(ptr);
}


void test_get_ptr_unallocated_frame(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    uint8_t* ptr = physical_memory_get_ptr(&pm, 0, 0);

    TEST_ASSERT_NULL(ptr);
}


void test_get_ptr_invalid_frame(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    uint8_t* ptr = physical_memory_get_ptr(&pm, FRAME_COUNT, 0);

    TEST_ASSERT_NULL(ptr);
}


void test_get_ptr_last_valid_offset(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));

    uint8_t* ptr = physical_memory_get_ptr(&pm, frame_index, FRAME_SIZE - 1);

    TEST_ASSERT_NOT_NULL(ptr);
}


void test_get_ptr_null_memory(void)
{
    uint8_t* ptr = physical_memory_get_ptr(NULL, 0, 0);

    TEST_ASSERT_NULL(ptr);
}


void test_write_and_read_memory(void)
{
    uint32_t frame_index;
    uint32_t offset = 100;
    uint8_t* address;
    uint8_t value_write = 42;
    uint8_t value_read;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));

    address = physical_memory_get_ptr(&pm, frame_index, offset);
    TEST_ASSERT_NOT_NULL(address);

    *address = value_write;
    value_read = *address;

    TEST_ASSERT_EQUAL_UINT8(value_write, value_read);
}


void test_write_and_read_multiple_offsets(void)
{
    uint32_t frame_index;

    uint32_t offset1 = 10;
    uint32_t offset2 = 100;
    uint32_t offset3 = 200;

    uint8_t* address1;
    uint8_t* address2;
    uint8_t* address3;

    uint8_t value1 = 10;
    uint8_t value2 = 20;
    uint8_t value3 = 30;
    uint8_t read1;
    uint8_t read2;
    uint8_t read3;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));

    address1 = physical_memory_get_ptr(&pm, frame_index, offset1);
    address2 = physical_memory_get_ptr(&pm, frame_index, offset2);
    address3 = physical_memory_get_ptr(&pm, frame_index, offset3);

    TEST_ASSERT_NOT_NULL(address1);
    TEST_ASSERT_NOT_NULL(address2);
    TEST_ASSERT_NOT_NULL(address3);

    *address1 = value1;
    *address2 = value2;
    *address3 = value3;

    read1 = *address1;
    read2 = *address2;
    read3 = *address3;

    TEST_ASSERT_EQUAL_UINT8(value1, read1);
    TEST_ASSERT_EQUAL_UINT8(value2, read2);
    TEST_ASSERT_EQUAL_UINT8(value3, read3);
}


void test_get_stats_all_frames_free(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_get_stats(&pm, &stats));
    TEST_ASSERT_EQUAL_UINT32(0, stats.allocated_frames);
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT, stats.free_frames);
}


void test_get_stats_some_frames_allocated(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    for (uint32_t i = 0; i < 5; ++i)
    {
        TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    }

    TEST_ASSERT_TRUE(physical_memory_get_stats(&pm, &stats));
    TEST_ASSERT_EQUAL_UINT32(5, stats.allocated_frames);
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT - 5, stats.free_frames);
}


void test_get_stats_all_frames_allocated(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));

    for (uint32_t i = 0; i < FRAME_COUNT; ++i)
    {
        TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    }

    TEST_ASSERT_TRUE(physical_memory_get_stats(&pm, &stats));
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT, stats.allocated_frames);
    TEST_ASSERT_EQUAL_UINT32(0, stats.free_frames);
}


void test_get_stats_after_free_frame(void)
{
    uint32_t frame_index;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_TRUE(physical_memory_free_frame(&pm, 0));
    TEST_ASSERT_TRUE(physical_memory_get_stats(&pm, &stats));

    TEST_ASSERT_EQUAL_UINT32(1, stats.allocated_frames);
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT - 1, stats.free_frames);
}


void test_get_stats_resets_previous_values(void)
{
    uint32_t frame_index;
    stats.allocated_frames = 100;
    stats.free_frames = 200;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_TRUE(physical_memory_get_stats(&pm, &stats));

    TEST_ASSERT_EQUAL_UINT32(1, stats.allocated_frames);
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT - 1, stats.free_frames);
}


void test_get_stats_null_memory(void)
{
    TEST_ASSERT_FALSE(physical_memory_get_stats(NULL, &stats));
}


void test_get_stats_null_output(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_FALSE(physical_memory_get_stats(&pm, NULL));
}


void test_get_stats_uninitialized_memory(void)
{
    TEST_ASSERT_FALSE(physical_memory_get_stats(&pm, &stats));
}


void test_is_frame_allocated_true(void)
{
    uint32_t frame_index;
    bool is_allocated = false;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_TRUE(physical_memory_is_frame_allocated(&pm, frame_index, &is_allocated));
    TEST_ASSERT_TRUE(is_allocated);
}


void test_is_frame_allocated_false(void)
{
    bool is_allocated = true;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_is_frame_allocated(&pm, 0, &is_allocated));
    TEST_ASSERT_FALSE(is_allocated);
}


void test_is_frame_allocated_after_free(void)
{
    uint32_t frame_index;
    bool is_allocated = true;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_TRUE(physical_memory_allocate_frame(&pm, &frame_index));
    TEST_ASSERT_TRUE(physical_memory_free_frame(&pm, frame_index));
    TEST_ASSERT_TRUE(physical_memory_is_frame_allocated(&pm, frame_index, &is_allocated));
    TEST_ASSERT_FALSE(is_allocated);
}


void test_is_frame_allocated_out_of_range(void)
{
    bool is_allocated = false;

    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_FALSE(physical_memory_is_frame_allocated(&pm, FRAME_COUNT, &is_allocated));
}


void test_is_frame_allocated_null_memory(void)
{
    bool is_allocated = false;

    TEST_ASSERT_FALSE(physical_memory_is_frame_allocated(NULL, 0, &is_allocated));
}


void test_is_frame_allocated_null_output(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&pm));
    TEST_ASSERT_FALSE(physical_memory_is_frame_allocated(&pm, 0, NULL));
}


void test_is_frame_allocated_uninitialized_memory(void)
{
    bool is_allocated = false;

    TEST_ASSERT_FALSE(physical_memory_is_frame_allocated(&pm, 0, &is_allocated));
}



int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_physical_memory_init);
    RUN_TEST(test_init_null_memory);

    RUN_TEST(test_allocate_first_frame);
    RUN_TEST(test_allocate_multiple_frames);
    RUN_TEST(test_allocate_all_frames);
    RUN_TEST(test_allocate_frame_null_output);

    RUN_TEST(test_free_first_frame);
    RUN_TEST(test_free_frame_twice);
    RUN_TEST(test_free_frame_out_of_range);
    RUN_TEST(test_free_unallocated_frame);
    RUN_TEST(test_reallocate_freed_frame);
    RUN_TEST(test_free_frame_null_memory);

    RUN_TEST(test_get_ptr_correct_address);
    RUN_TEST(test_get_ptr_illegal_offset);
    RUN_TEST(test_get_ptr_unallocated_frame);
    RUN_TEST(test_get_ptr_invalid_frame);
    RUN_TEST(test_get_ptr_last_valid_offset);
    RUN_TEST(test_get_ptr_null_memory);

    RUN_TEST(test_write_and_read_memory);
    RUN_TEST(test_write_and_read_multiple_offsets);

    RUN_TEST(test_get_stats_all_frames_free);
    RUN_TEST(test_get_stats_some_frames_allocated);
    RUN_TEST(test_get_stats_all_frames_allocated);
    RUN_TEST(test_get_stats_after_free_frame);
    RUN_TEST(test_get_stats_resets_previous_values);
    RUN_TEST(test_get_stats_null_memory);
    RUN_TEST(test_get_stats_null_output);
    RUN_TEST(test_get_stats_uninitialized_memory);

    RUN_TEST(test_is_frame_allocated_true);
    RUN_TEST(test_is_frame_allocated_false);
    RUN_TEST(test_is_frame_allocated_after_free);
    RUN_TEST(test_is_frame_allocated_out_of_range);
    RUN_TEST(test_is_frame_allocated_null_memory);
    RUN_TEST(test_is_frame_allocated_null_output);
    RUN_TEST(test_is_frame_allocated_uninitialized_memory);

    return UNITY_END();
}