# Makefile for Hierarchical Memory Simulation with Cache

CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGETS = demo test_message test_cache benchmark

# Source files
MESSAGE_SRC = message.c
CACHE_SRC = cache.c
MSG_CACHE_SRC = message_cache.c
DEMO_SRC = demo.c
TEST_SRC = test_message.c
TEST_CACHE_SRC = test_cache.c
BENCHMARK_SRC = benchmark.c

# Headers
HEADERS = message.h cache.h message_cache.h config.h

# Object files
MESSAGE_OBJ = message.o
CACHE_OBJ = cache.o
MSG_CACHE_OBJ = message_cache.o
DEMO_OBJ = demo.o
TEST_OBJ = test_message.o
TEST_CACHE_OBJ = test_cache.o
BENCHMARK_OBJ = benchmark.o

# Default target
all: $(TARGETS)

# Build demo program (original, no cache)
demo: $(DEMO_OBJ) $(MESSAGE_OBJ)
	$(CC) $(CFLAGS) -o demo $(DEMO_OBJ) $(MESSAGE_OBJ)

# Build original test program (no cache)
test_message: $(TEST_OBJ) $(MESSAGE_OBJ)
	$(CC) $(CFLAGS) -o test_message $(TEST_OBJ) $(MESSAGE_OBJ)

# Build cache test program
test_cache: $(TEST_CACHE_OBJ) $(MSG_CACHE_OBJ) $(CACHE_OBJ) $(MESSAGE_OBJ)
	$(CC) $(CFLAGS) -o test_cache $(TEST_CACHE_OBJ) $(MSG_CACHE_OBJ) $(CACHE_OBJ) $(MESSAGE_OBJ)

# Build benchmark program
benchmark: $(BENCHMARK_OBJ) $(MSG_CACHE_OBJ) $(CACHE_OBJ) $(MESSAGE_OBJ)
	$(CC) $(CFLAGS) -o benchmark $(BENCHMARK_OBJ) $(MSG_CACHE_OBJ) $(CACHE_OBJ) $(MESSAGE_OBJ)

# Compile object files
demo.o: $(DEMO_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(DEMO_SRC)

test_message.o: $(TEST_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(TEST_SRC)

test_cache.o: $(TEST_CACHE_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(TEST_CACHE_SRC)

benchmark.o: $(BENCHMARK_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(BENCHMARK_SRC)

message.o: $(MESSAGE_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(MESSAGE_SRC)

cache.o: $(CACHE_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(CACHE_SRC)

message_cache.o: $(MSG_CACHE_SRC) $(HEADERS)
	$(CC) $(CFLAGS) -c $(MSG_CACHE_SRC)

# Run original demo (no cache)
run-demo: demo
	@echo "Running message system demonstration (no cache)..."
	./demo

# Run original tests (no cache)
test: test_message
	@echo "Running message system tests (no cache)..."
	./test_message

# Run cache tests
test-cache: test_cache
	@echo "Running cache system tests..."
	./test_cache

# Run benchmark
run-benchmark: benchmark
	@echo "Running cache performance benchmark..."
	./benchmark

# Run all tests
test-all: test test-cache
	@echo "All tests completed."

# Run tests with memory checking
test-memory: test_message
	@echo "Running memory leak detection..."
	@if command -v valgrind >/dev/null 2>&1; then \
		valgrind --leak-check=full --show-leak-kinds=all ./test_message; \
	else \
		echo "Valgrind not available, running normal test..."; \
		./test_message; \
	fi

# Clean up generated files
clean:
	rm -f $(TARGETS)
	rm -f *.o
	rm -rf *.dSYM
	rm -rf message_store

# Create submission tar file
submit: clean
	tar -cvf WuY.CS5600.Practicum1.tar *.c *.h Makefile README.md RESULTS.txt HOW_TO_USE.txt

# Help target
help:
	@echo "Available targets:"
	@echo "  all           - Build all programs (default)"
	@echo "  demo          - Build original demonstration program"
	@echo "  test_message  - Build original test program"
	@echo "  test_cache    - Build cache test program"
	@echo "  benchmark     - Build benchmark program"
	@echo "  run-demo      - Run original demonstration"
	@echo "  test          - Run original tests"
	@echo "  test-cache    - Run cache tests"
	@echo "  run-benchmark - Run performance benchmark"
	@echo "  test-all      - Run all tests"
	@echo "  test-memory   - Run tests with memory leak detection"
	@echo "  clean         - Remove generated files"
	@echo "  submit        - Create submission tar file"
	@echo "  help          - Show this help message"

.PHONY: all run-demo test test-cache run-benchmark test-all test-memory clean submit help
