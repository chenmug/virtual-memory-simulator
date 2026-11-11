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

# Test configuration
TEST_SOURCES = tests/test_physical_memory.c \
               src/core/physical_memory.c \
               $(UNITY_DIR)/unity.c

TEST_EXECUTABLE = $(BUILD_DIR)/test_physical_memory
SANITIZE_EXECUTABLE = $(BUILD_DIR)/test_physical_memory_sanitize


# Build directory
$(BUILD_DIR):
	@mkdir -p $(BUILD_DIR)


# Build tests
$(TEST_EXECUTABLE): $(TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING TESTS..."
	@$(CC) $(CFLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(TEST_SOURCES) -o $(TEST_EXECUTABLE)


# Run tests
test: $(TEST_EXECUTABLE)
	@echo "RUNNING TESTS..."
	@./$(TEST_EXECUTABLE)


# Build and run tests with sanitizers
sanitize: $(TEST_SOURCES) | $(BUILD_DIR)
	@echo "BUILDING TESTS WITH SANITIZERS..."
	@$(CC) $(CFLAGS) $(SANITIZER_FLAGS) -I$(INCLUDE_DIR) -I$(UNITY_DIR) $(TEST_SOURCES) -o $(SANITIZE_EXECUTABLE)
	@echo "RUNNING TESTS WITH SANITIZERS..."
	@./$(SANITIZE_EXECUTABLE)


# Clean build files
clean:
	@echo "CLEANING BUILD FILES..."
	@rm -rf $(BUILD_DIR)


.PHONY: test sanitize clean