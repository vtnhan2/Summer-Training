# Circular Buffer Project Makefile
# Compiler and flags configuration
CC      := gcc
CFLAGS  := -std=c11 -O2 -Wall -Wextra -Werror -g
DEBUG_CFLAGS := $(CFLAGS) -DDEBUG

# Source files with consistent naming
MAIN_SRC    := cb-main.c
TEST_SRC    := cb-test.c
EXAMPLE_SRC := cb-example.c
LIB_SRC     := cbuffer.c
HDR         := cbuffer.h

# Output executables with consistent naming
MAIN_EXEC    := cb-main
TEST_EXEC    := cb-test
EXAMPLE_EXEC := cb-example
LIB_FILE     := libcbuffer.a

# Default target
.PHONY: all lib test example run clean info help
all: info

info:
	@echo "==============================================="
	@echo "    Circular Buffer Project Build System"
	@echo "==============================================="
	@echo "Available targets:"
	@echo "  lib     - Build static library"
	@echo "  run     - Run main program (cb-main.c)"
	@echo "  test    - Run unit tests (cb-test.c)"
	@echo "  example - Run example program (cb-example.c)"
	@echo "  clean   - Remove all build artifacts"
	@echo "  help    - Show detailed help"
	@echo ""
	@echo "Note: Each target requires a main function in the respective source file"
	@echo "==============================================="

help: info

# Build static library
lib: $(LIB_FILE)

$(LIB_FILE): cbuffer.o
	@echo "[BUILD] Creating static library: $(LIB_FILE)"
	ar rcs $@ $^

cbuffer.o: $(LIB_SRC) $(HDR)
	@echo "[COMPILE] Compiling library source: $(LIB_SRC)"
	$(CC) $(CFLAGS) -c $(LIB_SRC) -o $@

# Run main program - executes cb-main.c if it contains main function
run:
	@echo "[TARGET] Running main program..."
	@if [ -f $(MAIN_SRC) ] && grep -q "int[[:space:]]*main" $(MAIN_SRC); then \
		echo "[BUILD] Compiling $(MAIN_SRC) -> $(MAIN_EXEC)"; \
		$(CC) $(CFLAGS) $(LIB_SRC) $(MAIN_SRC) -o $(MAIN_EXEC); \
		echo "[EXECUTE] Running $(MAIN_EXEC)"; \
		./$(MAIN_EXEC); \
	else \
		echo "[SKIP] $(MAIN_SRC) not found or missing 'int main' function."; \
		echo "       Create $(MAIN_SRC) with main function to enable this target."; \
	fi

# Run unit tests - executes cb-test.c if it contains main function
test:
	@echo "[TARGET] Running unit tests..."
	@if [ -f $(TEST_SRC) ] && grep -q "int[[:space:]]*main" $(TEST_SRC); then \
		echo "[BUILD] Compiling $(TEST_SRC) -> $(TEST_EXEC)"; \
		$(CC) $(DEBUG_CFLAGS) $(LIB_SRC) $(TEST_SRC) -o $(TEST_EXEC); \
		echo "[EXECUTE] Running $(TEST_EXEC)"; \
		./$(TEST_EXEC); \
	else \
		echo "[SKIP] $(TEST_SRC) not found or missing 'int main' function."; \
		echo "       Create $(TEST_SRC) with main function to enable this target."; \
	fi

# Run example program - executes cb-example.c if it contains main function
example:
	@echo "[TARGET] Running example program..."
	@if [ -f $(EXAMPLE_SRC) ] && grep -q "int[[:space:]]*main" $(EXAMPLE_SRC); then \
		echo "[BUILD] Compiling $(EXAMPLE_SRC) -> $(EXAMPLE_EXEC)"; \
		$(CC) $(CFLAGS) $(LIB_SRC) $(EXAMPLE_SRC) -o $(EXAMPLE_EXEC); \
		echo "[EXECUTE] Running $(EXAMPLE_EXEC)"; \
		./$(EXAMPLE_EXEC); \
	else \
		echo "[SKIP] $(EXAMPLE_SRC) not found or missing 'int main' function."; \
		echo "       Create $(EXAMPLE_SRC) with main function to enable this target."; \
	fi

# Clean all build artifacts
clean:
	@echo "[CLEAN] Removing build artifacts..."
	rm -f *.o *.a $(MAIN_EXEC) $(TEST_EXEC) $(EXAMPLE_EXEC)
	@echo "[CLEAN] Build directory cleaned successfully."
