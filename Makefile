# # Compiler
# CC = gcc

# # Compiler flags
# CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic

# # Sanitizer flags
# SANITIZER_FLAGS = -fsanitize=address,undefined -fno-omit-frame-pointer

# # Directories
# INCLUDE_DIR = include
# UNITY_DIR = external/Unity/src
# BUILD_DIR = build

# # Test configuration
# TEST_SOURCES = tests/test_physical_memory.c \
#                src/core/physical_memory.c \
#                $(UNITY_DIR)/unity.c

# TEST_EXECUTABLE = $(BUILD_DIR)/test_physical_memory
# SANITIZE_EXECUTABLE = $(BUILD_DIR)/test_physical_memory_sanitize


# # Build directory
# $(BUILD_DIR):
# 	@mkdir -p $(BUILD_DIR)


# # Build tests
# $(TEST_EXECUTABLE): $(TEST_SOURCES) | $(BUILD_DIR)
# 	@echo "BUILDING TESTS..."
# 	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(TEST_SOURCES) -o $(TEST_EXECUTABLE)


# # Run tests
# test: $(TEST_EXECUTABLE)
# 	@echo "RUNNING TESTS..."
# 	@./$(TEST_EXECUTABLE)


# # Build and run tests with sanitizers
# sanitize: $(TEST_SOURCES) | $(BUILD_DIR)
# 	@echo "BUILDING TESTS WITH SANITIZERS..."
# 	@$(CC) $(CFLAGS) $(SANITIZER_FLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(TEST_SOURCES) -o $(SANITIZE_EXECUTABLE)
# 	@echo "RUNNING TESTS WITH SANITIZERS..."
# 	@./$(SANITIZE_EXECUTABLE)


# # Clean build files
# clean:
# 	@echo "CLEANING BUILD FILES..."
# 	@rm -rf $(BUILD_DIR)


# .PHONY: test sanitize clean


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

# Test sources
PHYSICAL_MEMORY_TEST_SOURCES = tests/test_physical_memory.c \
                               src/core/physical_memory.c \
                               $(UNITY_DIR)/unity.c

VIRTUAL_ADDRESS_TEST_SOURCES = tests/test_virtual_address.c \
                               src/core/virtual_address.c \
                               $(UNITY_DIR)/unity.c

# Test executables
PHYSICAL_MEMORY_TEST = $(BUILD_DIR)/test_physical_memory
VIRTUAL_ADDRESS_TEST = $(BUILD_DIR)/test_virtual_address

# All test executables
TEST_EXECUTABLES = $(PHYSICAL_MEMORY_TEST) \
                   $(VIRTUAL_ADDRESS_TEST)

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

# Build and run all tests
test: $(TEST_EXECUTABLES)
	@echo "\nRUNNING ALL TESTS..."
	@./$(PHYSICAL_MEMORY_TEST)
	@./$(VIRTUAL_ADDRESS_TEST)

# Build and run all tests with sanitizers
sanitize: CFLAGS += $(SANITIZER_FLAGS)
sanitize: clean $(TEST_EXECUTABLES)
	@echo "\nRUNNING ALL TESTS WITH SANITIZERS..."
	@./$(PHYSICAL_MEMORY_TEST)
	@./$(VIRTUAL_ADDRESS_TEST)

# Clean build files
clean:
	@echo "CLEANING BUILD FILES..."
	@rm -rf $(BUILD_DIR)

.PHONY: test sanitize clean