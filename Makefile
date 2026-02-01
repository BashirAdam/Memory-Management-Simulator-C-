CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm

# Source files
SOURCES = memory_manager.c
HEADERS = memory_manager.h

# Object files
OBJECTS = $(SOURCES:.c=.o)

# Executables
SIMULATOR = simulator
TEST_RUNNER = test_runner

# Default target
all: $(SIMULATOR) $(TEST_RUNNER)

# Simulator executable
$(SIMULATOR): main.c $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Test runner executable
$(TEST_RUNNER): test.c $(OBJECTS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Object files
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $<

# Run simulator
run: $(SIMULATOR)
	./$(SIMULATOR)

# Run tests
test-run: $(TEST_RUNNER)
	./$(TEST_RUNNER)

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(SIMULATOR) $(TEST_RUNNER)

# Phony targets
.PHONY: all run test-run clean
