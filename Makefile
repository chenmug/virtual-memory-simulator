# Compiler
CC = gcc

# Compiler flags
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

# Sanitizer flags
SANITIZER_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

# Directories
INCLUDE_DIR = include
UNITY_DIR = external/Unity/src
BUILD_DIR = build

# ncurses flags
NCURSES_CFLAGS = $(shell pkg-config --cflags ncursesw)
NCURSES_LIBS = $(shell pkg-config --libs ncursesw)


# Core sources
CORE_SOURCES = $(wildcard src/core/*.c)

# UI sources
UI_SOURCES = $(wildcard src/ui/*.c)

# Simulator
SIMULATOR = $(BUILD_DIR)/virtual_memory_simulator
SIMULATOR_SOURCES = $(CORE_SOURCES) $(UI_SOURCES)


# Test sources
PHYSICAL_MEMORY_TEST_SOURCES = tests/test_physical_memory.c \
                               src/core/physical_memory.c \
                               $(UNITY_DIR)/unity.c

VIRTUAL_ADDRESS_TEST_SOURCES = tests/test_virtual_address.c \
                               src/core/virtual_address.c \
                               $(UNITY_DIR)/unity.c

PAGE_TABLE_ENTRY_TEST_SOURCES = tests/test_page_table_entry.c \
                               	src/core/page_table_entry.c \
                               	$(UNITY_DIR)/unity.c

PAGE_TABLE_TEST_SOURCES = tests/test_page_table.c \
                          src/core/page_table.c \
                          $(UNITY_DIR)/unity.c

PAGE_DIRECTORY_TEST_SOURCES = tests/test_page_directory.c \
                              src/core/page_directory.c \
							  src/core/page_table.c \
                              $(UNITY_DIR)/unity.c

PAGE_TABLE_MANAGER_TEST_SOURCES = tests/test_page_table_manager.c \
                                  src/core/page_table_manager.c \
                                  src/core/page_directory.c \
                                  src/core/page_table.c \
                                  src/core/page_table_entry.c \
                                  src/core/virtual_address.c \
                                  src/core/physical_memory.c \
                                  $(UNITY_DIR)/unity.c

TLB_TEST_SOURCES = tests/test_tlb.c \
				   src/core/tlb.c \
                   src/core/page_table_entry.c \
                   $(UNITY_DIR)/unity.c


MMU_TEST_SOURCES = tests/test_mmu.c \
				   src/core/mmu.c \
				   src/core/tlb.c \
                   src/core/page_table_manager.c \
                   src/core/page_directory.c \
                   src/core/page_table.c \
                   src/core/page_table_entry.c \
                   src/core/virtual_address.c \
                   src/core/physical_memory.c \
                   $(UNITY_DIR)/unity.c


PAGE_FAULT_HANDLER_TEST_SOURCES = tests/test_page_fault_handler.c \
				   src/core/page_fault_handler.c \
                   src/core/mmu.c \
				   src/core/tlb.c \
                   src/core/page_table_manager.c \
                   src/core/page_directory.c \
                   src/core/page_table.c \
                   src/core/page_table_entry.c \
                   src/core/virtual_address.c \
                   src/core/physical_memory.c \
                   $(UNITY_DIR)/unity.c



# Test executables
PHYSICAL_MEMORY_TEST = $(BUILD_DIR)/test_physical_memory
VIRTUAL_ADDRESS_TEST = $(BUILD_DIR)/test_virtual_address
PAGE_TABLE_ENTRY_TEST = $(BUILD_DIR)/test_page_table_entry
PAGE_TABLE_TEST = $(BUILD_DIR)/test_page_table
PAGE_DIRECTORY_TEST = $(BUILD_DIR)/test_page_directory
PAGE_TABLE_MANAGER_TEST = $(BUILD_DIR)/test_page_table_manager
TLB_TEST = $(BUILD_DIR)/test_tlb
MMU_TEST = $(BUILD_DIR)/test_mmu
PAGE_FAULT_HANDLER_TEST = $(BUILD_DIR)/test_page_fault_handler


# All test executables
TEST_EXECUTABLES = $(PHYSICAL_MEMORY_TEST) \
                   $(VIRTUAL_ADDRESS_TEST) \
				   $(PAGE_TABLE_ENTRY_TEST) \
				   $(PAGE_TABLE_TEST) \
				   $(PAGE_DIRECTORY_TEST) \
				   $(PAGE_TABLE_MANAGER_TEST) \
				   $(TLB_TEST) \
				   $(MMU_TEST) \
				   $(PAGE_FAULT_HANDLER_TEST)


# Build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)


# Build PhysicalMemory tests
$(PHYSICAL_MEMORY_TEST): $(PHYSICAL_MEMORY_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PHYSICAL MEMORY TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PHYSICAL_MEMORY_TEST_SOURCES) -o $@


# Build VirtualAddress tests
$(VIRTUAL_ADDRESS_TEST): $(VIRTUAL_ADDRESS_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING VIRTUAL ADDRESS TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(VIRTUAL_ADDRESS_TEST_SOURCES) -o $@


# Build PageTableEntry tests
$(PAGE_TABLE_ENTRY_TEST): $(PAGE_TABLE_ENTRY_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PAGE TABLE ENTRY TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PAGE_TABLE_ENTRY_TEST_SOURCES) -o $@


# Build PageTable tests
$(PAGE_TABLE_TEST): $(PAGE_TABLE_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PAGE TABLE TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PAGE_TABLE_TEST_SOURCES) -o $@


# Build PageDirectory tests
$(PAGE_DIRECTORY_TEST): $(PAGE_DIRECTORY_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PAGE DIRECTORY TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PAGE_DIRECTORY_TEST_SOURCES) -o $@


# Build PageTableManager tests
$(PAGE_TABLE_MANAGER_TEST): $(PAGE_TABLE_MANAGER_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PAGE TABLE MANAGER TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PAGE_TABLE_MANAGER_TEST_SOURCES) -o $@


# Build TLB tests
$(TLB_TEST): $(TLB_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING TLB TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(TLB_TEST_SOURCES) -o $@


# Build MMU tests
$(MMU_TEST): $(MMU_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING MMU TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(MMU_TEST_SOURCES) -o $@


# Build PageFaultHandler tests
$(PAGE_FAULT_HANDLER_TEST): $(PAGE_FAULT_HANDLER_TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING PAGE FAULT HANDLER TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(PAGE_FAULT_HANDLER_TEST_SOURCES) -o $@


# Build Virtual Memory Simulator
$(SIMULATOR): $(SIMULATOR_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING VIRTUAL MEMORY SIMULATOR..."
	@$(CC) $(CFLAGS) $(NCURSES_CFLAGS) \
		-I$(INCLUDE_DIR) \
		$(SIMULATOR_SOURCES) \
		-o $@ \
		$(NCURSES_LIBS)


# Build and run all tests
test: $(TEST_EXECUTABLES)
	@echo "\nRUNNING ALL TESTS..."
	@./$(PHYSICAL_MEMORY_TEST)
	@./$(VIRTUAL_ADDRESS_TEST)
	@./$(PAGE_TABLE_ENTRY_TEST)
	@./$(PAGE_TABLE_TEST)
	@./$(PAGE_DIRECTORY_TEST)
	@./$(PAGE_TABLE_MANAGER_TEST)
	@./$(TLB_TEST)
	@./$(MMU_TEST)
	@./$(PAGE_FAULT_HANDLER_TEST)


# Build and run all tests with sanitizers
sanitize: CFLAGS += $(SANITIZER_FLAGS)
sanitize: clean $(TEST_EXECUTABLES)
	@echo "\nRUNNING ALL TESTS WITH SANITIZERS..."
	@./$(PHYSICAL_MEMORY_TEST)
	@./$(VIRTUAL_ADDRESS_TEST)
	@./$(PAGE_TABLE_ENTRY_TEST)
	@./$(PAGE_TABLE_TEST)
	@./$(PAGE_DIRECTORY_TEST)
	@./$(PAGE_TABLE_MANAGER_TEST)
	@./$(TLB_TEST)
	@./$(MMU_TEST)
	@./$(PAGE_FAULT_HANDLER_TEST)


# Build simulator
simulator: $(SIMULATOR)


# Build and run simulator
run: $(SIMULATOR)
	@./$(SIMULATOR)


# Clean build files
clean:
	@echo "CLEANING BUILD FILES..."
	@rm -rf $(BUILD_DIR)

.PHONY: test sanitize simulator run clean