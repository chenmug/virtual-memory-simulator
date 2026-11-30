#include "unity.h"
#include "core/page_table_manager.h"
#include "core/virtual_address.h"
#include "core/page_table_entry.h"
#include <stdint.h>


static PageTableManager manager;
static PageDirectory page_directory;
static PhysicalMemory physical_memory;


void setUp(void)
{
    manager = (PageTableManager){0};
    page_directory = (PageDirectory){0};
    physical_memory = (PhysicalMemory){0};
}


void tearDown(void)
{
    page_directory_destroy(&page_directory);
    physical_memory_destroy(&physical_memory);
}


/**
 * @brief Initializes the Page Directory and Physical Memory.
 *
 * Used by tests that require both dependencies to be initialized.
 */
static void initialize_dependencies(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&page_directory));
    TEST_ASSERT_TRUE(physical_memory_init(&physical_memory));
}


/**
 * @brief Initializes all components, including the Page Table Manager.
 *
 * Used by tests that require a fully initialized environment.
 */
static void initialize_environment(void)
{
    initialize_dependencies();

    TEST_ASSERT_TRUE(page_table_manager_init(&manager, &page_directory, &physical_memory));
}


/**
 * @brief Counts the number of allocated physical frames.
 *
 * @return Number of frames currently marked as allocated.
 */
static uint32_t count_allocated_frames(void)
{
    uint32_t allocated_count = 0;

    for (uint32_t i = 0; i < FRAME_COUNT; ++i)
    {
        if (physical_memory.frame_bitmap[i])
        {
            ++allocated_count;
        }
    }

    return allocated_count;
}


void test_init_success(void)
{
    initialize_dependencies();

    TEST_ASSERT_TRUE(page_table_manager_init(&manager,&page_directory,&physical_memory));
    TEST_ASSERT_EQUAL_PTR(&page_directory, manager.page_directory);
    TEST_ASSERT_EQUAL_PTR(&physical_memory, manager.physical_memory);
}


void test_init_null_manager(void)
{
    initialize_dependencies();

    TEST_ASSERT_FALSE(page_table_manager_init(NULL, &page_directory, &physical_memory));
}


void test_init_null_page_directory(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&physical_memory));
    TEST_ASSERT_FALSE(page_table_manager_init(&manager, NULL, &physical_memory));
}


void test_init_null_physical_memory(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&page_directory));
    TEST_ASSERT_FALSE(page_table_manager_init(&manager, &page_directory, NULL));
}


void test_init_uninitialized_page_directory(void)
{
    TEST_ASSERT_TRUE(physical_memory_init(&physical_memory));
    TEST_ASSERT_FALSE(page_table_manager_init(&manager, &page_directory, &physical_memory));
}


void test_init_uninitialized_physical_memory(void)
{
    TEST_ASSERT_TRUE(page_directory_init(&page_directory));
    TEST_ASSERT_FALSE(page_table_manager_init(&manager, &page_directory, &physical_memory));
}


void test_init_twice_fails(void)
{
    initialize_environment();

    TEST_ASSERT_FALSE(page_table_manager_init(&manager, &page_directory, &physical_memory));
}


void test_init_twice_preserves_original_pointers(void)
{
    initialize_environment();

    PageDirectory* original_directory = manager.page_directory;
    PhysicalMemory* original_memory = manager.physical_memory;

    TEST_ASSERT_FALSE(page_table_manager_init(&manager, &page_directory, &physical_memory));
    TEST_ASSERT_EQUAL_PTR(original_directory, manager.page_directory);
    TEST_ASSERT_EQUAL_PTR(original_memory, manager.physical_memory);
}


void test_is_initialized_success(void)
{
    initialize_environment();

    TEST_ASSERT_TRUE(page_table_manager_is_initialized(&manager));
}


void test_is_initialized_null_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_is_initialized(NULL));
}


void test_is_initialized_uninitialized_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_is_initialized(&manager));
}


void test_is_initialized_missing_page_directory(void)
{
    initialize_dependencies();

    manager.physical_memory = &physical_memory;

    TEST_ASSERT_FALSE(page_table_manager_is_initialized(&manager));
}


void test_is_initialized_missing_physical_memory(void)
{
    initialize_dependencies();

    manager.page_directory = &page_directory;

    TEST_ASSERT_FALSE(page_table_manager_is_initialized(&manager));
}


void test_map_page_success(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ | PTE_WRITE));

    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    PageTable* table = page_directory_get_table(&page_directory, parts.page_directory_index);
    TEST_ASSERT_NOT_NULL(table);

    PageTableEntry* pte = page_table_get_entry(table, parts.page_table_index);

    TEST_ASSERT_NOT_NULL(pte);
    TEST_ASSERT_TRUE(pte_is_present(*pte));
    TEST_ASSERT_TRUE(pte_can_read(*pte));
    TEST_ASSERT_TRUE(pte_can_write(*pte));
    TEST_ASSERT_EQUAL_UINT32(1, count_allocated_frames());
}


void test_map_page_null_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_map_page(NULL, 0x1000u, PTE_READ));
}


void test_map_page_uninitialized_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_map_page(&manager, 0x1000u, PTE_READ));
}


void test_map_page_creates_page_table_if_missing(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;
    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    TEST_ASSERT_NULL(page_directory_get_table(&page_directory, parts.page_directory_index));
    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_NOT_NULL(page_directory_get_table(&page_directory, parts.page_directory_index));
}


void test_map_page_does_not_overwrite_existing_mapping(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));

    VirtualAddressParts parts = virtual_address_decode(virtual_address);
    PageTable* table = page_directory_get_table(&page_directory, parts.page_directory_index);
    PageTableEntry* pte = page_table_get_entry(table, parts.page_table_index);
    PageTableEntry original_pte = *pte;

    TEST_ASSERT_FALSE(page_table_manager_map_page(&manager, virtual_address, PTE_READ | PTE_WRITE));
    TEST_ASSERT_EQUAL_UINT32(original_pte, *pte);
    TEST_ASSERT_EQUAL_UINT32(1, count_allocated_frames());
}


void test_map_page_different_offsets_refer_to_same_page(void)
{
    initialize_environment();

    uint32_t virtual_address_1 = 0x12345010u;
    uint32_t virtual_address_2 = 0x12345ABCu;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address_1, PTE_READ));

    // Both addresses belong to the same virtual page.
    TEST_ASSERT_FALSE(page_table_manager_map_page(&manager, virtual_address_2, PTE_READ));
    TEST_ASSERT_EQUAL_UINT32(1, count_allocated_frames());
}


void test_map_page_invalid_flags_release_allocated_frame(void)
{
    initialize_environment();

    // Bit 4 is reserved and is not a valid PTE flag.
    uint32_t invalid_flags = PTE_READ | (1u << 4);

    TEST_ASSERT_FALSE(page_table_manager_map_page(&manager, 0x1000u, invalid_flags));

    // The frame allocated before PTE creation must be released.
    TEST_ASSERT_EQUAL_UINT32(0, count_allocated_frames());
}


void test_map_page_fails_when_no_frames_are_available(void)
{
    initialize_environment();

    uint32_t frame_index;

    // Allocate all available physical frames.
    for (uint32_t i = 0; i < FRAME_COUNT; ++i)
    {
        TEST_ASSERT_TRUE(physical_memory_allocate_frame(&physical_memory, &frame_index));
    }

    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT, count_allocated_frames());

    // Mapping must fail because no free frame remains.
    TEST_ASSERT_FALSE(page_table_manager_map_page(&manager, 0x1000u, PTE_READ));
    TEST_ASSERT_EQUAL_UINT32(FRAME_COUNT, count_allocated_frames());
}


void test_map_page_sets_present_flag(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x1000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));

    VirtualAddressParts parts = virtual_address_decode(virtual_address);
    PageTable* table = page_directory_get_table(&page_directory, parts.page_directory_index);
    PageTableEntry* pte = page_table_get_entry(table, parts.page_table_index);

    TEST_ASSERT_TRUE(pte_is_present(*pte));
}


void test_unmap_page_success(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_EQUAL_UINT32(1, count_allocated_frames());
    TEST_ASSERT_TRUE(page_table_manager_unmap_page(&manager, virtual_address));
    TEST_ASSERT_EQUAL_UINT32(0, count_allocated_frames());
}


void test_unmap_page_null_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_unmap_page(NULL, 0x1000u));
}


void test_unmap_page_uninitialized_manager(void)
{
    TEST_ASSERT_FALSE(page_table_manager_unmap_page(&manager, 0x1000u));
}


void test_unmap_page_missing_page_table(void)
{
    initialize_environment();

    TEST_ASSERT_FALSE(page_table_manager_unmap_page(&manager, 0x1000u));
}


void test_unmap_page_not_mapped(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x1000u;
    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    // Create the Page Table without mapping a physical frame
    TEST_ASSERT_TRUE(page_directory_create_table(&page_directory, parts.page_directory_index));
    TEST_ASSERT_FALSE(page_table_manager_unmap_page(&manager, virtual_address));
    TEST_ASSERT_EQUAL_UINT32(0, count_allocated_frames());
}


void test_unmap_page_clears_pte(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    VirtualAddressParts parts = virtual_address_decode(virtual_address);
    PageTable* table = page_directory_get_table(&page_directory, parts.page_directory_index);
    PageTableEntry* pte = page_table_get_entry(table, parts.page_table_index);

    TEST_ASSERT_TRUE(pte_is_present(*pte));
    TEST_ASSERT_TRUE(page_table_manager_unmap_page(&manager, virtual_address));
    TEST_ASSERT_EQUAL_UINT32(0, *pte);
}


void test_unmap_page_keeps_page_table_allocated(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345000u;
    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_unmap_page(&manager, virtual_address));

    // The Page Table remains allocated even when it contains no mappings
    TEST_ASSERT_NOT_NULL(page_directory_get_table(&page_directory, parts.page_directory_index));
}


void test_unmap_page_twice_fails(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x1000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_unmap_page(&manager, virtual_address));
    TEST_ASSERT_FALSE(page_table_manager_unmap_page(&manager, virtual_address));
    TEST_ASSERT_EQUAL_UINT32(0, count_allocated_frames());
}


void test_translate_success(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345ABCu;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    uint32_t expected_flags = PTE_READ | PTE_PRESENT;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_translate(&manager, virtual_address, &physical_address, &flags));

    VirtualAddressParts parts = virtual_address_decode(virtual_address);
    PageTable* table = page_directory_get_table(&page_directory, parts.page_directory_index);
    PageTableEntry* pte = page_table_get_entry(table, parts.page_table_index);

    uint32_t frame_number = pte_get_frame_number(*pte);
    uint32_t expected_address = (frame_number * FRAME_SIZE) + parts.page_offset;

    TEST_ASSERT_EQUAL_UINT32(expected_address, physical_address);
    TEST_ASSERT_EQUAL_UINT32(expected_flags, flags);
}


void test_translate_preserves_page_offset(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x12345ABCu;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_translate(&manager, virtual_address, &physical_address, &flags));

    // The page offset must remain unchanged during translation.
    TEST_ASSERT_EQUAL_UINT32(virtual_address & BIT_MASK(PAGE_OFFSET_BITS), physical_address & BIT_MASK(PAGE_OFFSET_BITS));
}


void test_translate_null_manager(void)
{
    uint32_t physical_address = 0;
    uint32_t flags;

    TEST_ASSERT_FALSE(page_table_manager_translate(NULL, 0x1000u, &physical_address, &flags));
}


void test_translate_null_output_parameter(void)
{
    initialize_environment();

    uint32_t flags;

    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, 0x1000u, NULL, &flags));
}


void test_translate_null_flags(void)
{
    initialize_environment();

    uint32_t physical_address = 0;

    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, 0x1000u, &physical_address, NULL));
}


void test_translate_uninitialized_manager(void)
{
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, 0x1000u, &physical_address, &flags));
}


void test_translate_missing_page_table(void)
{
    initialize_environment();

    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, 0x1000u, &physical_address, &flags));
}


void test_translate_not_present_pte(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x1000u;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    VirtualAddressParts parts = virtual_address_decode(virtual_address);

    // Create a Page Table, but do not map a physical frame
    TEST_ASSERT_TRUE(page_directory_create_table(&page_directory, parts.page_directory_index));
    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, virtual_address, &physical_address, &flags));
}


void test_translate_does_not_modify_output_on_failure(void)
{
    initialize_environment();

    uint32_t physical_address = 0xDEADBEEFu;
    uint32_t flags = 0xCAFEBABEu;

    TEST_ASSERT_FALSE(page_table_manager_translate(&manager, 0x1000u, &physical_address, &flags));
    // The output parameter must remain unchanged on failure
    TEST_ASSERT_EQUAL_UINT32(0xDEADBEEFu, physical_address);
    TEST_ASSERT_EQUAL_UINT32(0xCAFEBABEu, flags);
}


void test_translate_does_not_allocate_frames(void)
{
    initialize_environment();

    uint32_t virtual_address = 0x1000u;
    uint32_t physical_address = 0;
    uint32_t flags = 0;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, virtual_address, PTE_READ));

    uint32_t allocated_before = count_allocated_frames();

    TEST_ASSERT_TRUE(page_table_manager_translate(&manager, virtual_address, &physical_address, &flags));
    TEST_ASSERT_EQUAL_UINT32(allocated_before, count_allocated_frames());
}


void test_get_mappings_no_active_mappings(void)
{
    initialize_environment();

    PageMapping mappings[3];
    uint32_t count = page_table_manager_get_mappings(&manager, mappings, 3);

    TEST_ASSERT_EQUAL_UINT32(0, count);
}


void test_get_mappings_success(void)
{
    initialize_environment();

    uint32_t address_1 = 0x00401000u;
    uint32_t address_2 = 0x00002000u;
    uint32_t address_3 = 0x00001000u;

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, address_1, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, address_2, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, address_3, PTE_READ));

    PageMapping mappings[3];

    uint32_t count = page_table_manager_get_mappings(&manager, mappings, 3);

    TEST_ASSERT_EQUAL_UINT32(3, count);

    // Mappings should be returned in ascending directory/table index order.
    TEST_ASSERT_EQUAL_UINT32(address_3, mappings[0].virtual_address);
    TEST_ASSERT_EQUAL_UINT32(address_2, mappings[1].virtual_address);
    TEST_ASSERT_EQUAL_UINT32(address_1, mappings[2].virtual_address);

    // Verify that each mapping contains the correct physical frame number.
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t physical_address = 0;
        uint32_t flags = 0;

        TEST_ASSERT_TRUE(page_table_manager_translate(&manager, mappings[i].virtual_address, &physical_address, &flags));
        TEST_ASSERT_EQUAL_UINT32(physical_address / FRAME_SIZE, mappings[i].physical_frame_number);
    }
}


void test_get_mappings_respects_max_capacity(void)
{
    initialize_environment();

    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, 0x3000u, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, 0x1000u, PTE_READ));
    TEST_ASSERT_TRUE(page_table_manager_map_page(&manager, 0x2000u, PTE_READ));

    PageMapping mappings[3] = {0};

    // Set a sentinel value to verify that the third entry remains untouched.
    mappings[2].virtual_address = 0xDEADBEEFu;

    uint32_t count = page_table_manager_get_mappings(&manager, mappings, 2);

    TEST_ASSERT_EQUAL_UINT32(2, count);
    TEST_ASSERT_EQUAL_UINT32(0x1000u, mappings[0].virtual_address);
    TEST_ASSERT_EQUAL_UINT32(0x2000u, mappings[1].virtual_address);
    TEST_ASSERT_EQUAL_UINT32(0xDEADBEEFu, mappings[2].virtual_address);
}


void test_get_mappings_null_manager(void)
{
    initialize_environment();

    PageMapping mappings[3];

    TEST_ASSERT_EQUAL_UINT32(0, page_table_manager_get_mappings(NULL, mappings, 3));
}


void test_get_mappings_uninitialized_manager(void)
{
    PageMapping mappings[3];

    TEST_ASSERT_EQUAL_UINT32(0, page_table_manager_get_mappings(&manager, mappings, 3));
}


void test_get_mappings_null_array(void)
{
    initialize_environment();

    TEST_ASSERT_EQUAL_UINT32(0, page_table_manager_get_mappings(&manager, NULL, 3));
}


void test_get_mappings_zero_capacity(void)
{
    initialize_environment();

    PageMapping mappings[3];

    TEST_ASSERT_EQUAL_UINT32(0, page_table_manager_get_mappings(&manager, mappings, 0));
}



int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_init_success);
    RUN_TEST(test_init_null_manager);
    RUN_TEST(test_init_null_page_directory);
    RUN_TEST(test_init_null_physical_memory);
    RUN_TEST(test_init_uninitialized_page_directory);
    RUN_TEST(test_init_uninitialized_physical_memory);
    RUN_TEST(test_init_twice_fails);
    RUN_TEST(test_init_twice_preserves_original_pointers);

    RUN_TEST(test_is_initialized_success);
    RUN_TEST(test_is_initialized_null_manager);
    RUN_TEST(test_is_initialized_uninitialized_manager);
    RUN_TEST(test_is_initialized_missing_page_directory);
    RUN_TEST(test_is_initialized_missing_physical_memory);

    RUN_TEST(test_map_page_success);
    RUN_TEST(test_map_page_null_manager);
    RUN_TEST(test_map_page_uninitialized_manager);
    RUN_TEST(test_map_page_creates_page_table_if_missing);
    RUN_TEST(test_map_page_does_not_overwrite_existing_mapping);
    RUN_TEST(test_map_page_different_offsets_refer_to_same_page);
    RUN_TEST(test_map_page_invalid_flags_release_allocated_frame);
    RUN_TEST(test_map_page_fails_when_no_frames_are_available);
    RUN_TEST(test_map_page_sets_present_flag);

    RUN_TEST(test_unmap_page_success);
    RUN_TEST(test_unmap_page_null_manager);
    RUN_TEST(test_unmap_page_uninitialized_manager);
    RUN_TEST(test_unmap_page_missing_page_table);
    RUN_TEST(test_unmap_page_not_mapped);
    RUN_TEST(test_unmap_page_clears_pte);
    RUN_TEST(test_unmap_page_keeps_page_table_allocated);
    RUN_TEST(test_unmap_page_twice_fails);

    RUN_TEST(test_translate_success);
    RUN_TEST(test_translate_preserves_page_offset);
    RUN_TEST(test_translate_null_manager);
    RUN_TEST(test_translate_null_output_parameter);
    RUN_TEST(test_translate_null_flags);
    RUN_TEST(test_translate_uninitialized_manager);
    RUN_TEST(test_translate_missing_page_table);
    RUN_TEST(test_translate_not_present_pte);
    RUN_TEST(test_translate_does_not_modify_output_on_failure);
    RUN_TEST(test_translate_does_not_allocate_frames);

    RUN_TEST(test_get_mappings_no_active_mappings);
    RUN_TEST(test_get_mappings_success);
    RUN_TEST(test_get_mappings_respects_max_capacity);
    RUN_TEST(test_get_mappings_null_manager);
    RUN_TEST(test_get_mappings_uninitialized_manager);
    RUN_TEST(test_get_mappings_null_array);
    RUN_TEST(test_get_mappings_zero_capacity);

    return UNITY_END();
}