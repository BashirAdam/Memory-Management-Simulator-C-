# Memory Management Simulator (C)

A comprehensive memory allocation simulator implementing three different allocation strategies: **First Fit**, **Best Fit**, and **Worst Fit**.

## Features

### Allocation Strategies

1. **First Fit** - Allocates from the first free block that is large enough
   - Fastest allocation time
   - Can lead to fragmentation
   
2. **Best Fit** - Allocates from the smallest free block that fits
   - Minimizes wasted space in allocated blocks
   - Slower allocation, more fragmentation over time
   
3. **Worst Fit** - Allocates from the largest free block
   - Leaves larger free blocks available
   - Can reduce fragmentation in some scenarios
   - Less commonly used in practice

### Core Operations

- **Allocate Memory** - Allocate memory with specified strategy
- **Deallocate Memory** - Free memory from a process
- **Coalesce Blocks** - Automatically merge adjacent free blocks
- **Compact Memory** - Move allocations to eliminate internal fragmentation
- **Display Layout** - Visualize current memory state
- **Show Statistics** - Fragmentation and efficiency metrics

## Project Structure

```
memory_manager.h        - Header file with data structures and function declarations
memory_manager.c        - Core implementation of allocation strategies
main.c                  - Interactive menu-driven simulator
test.c                  - Comprehensive unit tests
Makefile                - Build configuration
README.md               - This file
```

## Data Structures

### MemoryBlock
```c
typedef struct MemoryBlock {
    uint32_t start;           // Start address
    uint32_t size;            // Size in bytes
    bool is_allocated;        // Allocation status
    int process_id;           // Process identifier
    struct MemoryBlock *next; // Linked list pointer
} MemoryBlock;
```

### MemoryManager
```c
typedef struct {
    uint32_t total_memory;      // Total memory size
    MemoryBlock *free_list;     // Linked list of blocks
    uint32_t total_allocated;   // Total allocated bytes
    uint32_t allocation_count;  // Successful allocations
    uint32_t failed_allocations; // Failed allocation attempts
} MemoryManager;
```

## Metrics Tracked

### Fragmentation Analysis
- **Number of Free Blocks** - Count of fragmented free regions
- **Largest Free Block** - Biggest contiguous free space available
- **Internal Fragmentation** - Percentage of wasted space due to fragmentation

### Allocation Efficiency
- **Success Rate** - Percentage of successful allocations
- **Memory Utilization** - Percentage of memory currently allocated
- **Allocation Attempts** - Total allocation requests made

## Building

### With Makefile
```bash
make all       # Build all targets
make main      # Build interactive simulator
make test      # Build unit tests
make run       # Run interactive simulator
make test-run  # Run unit tests
make clean     # Remove generated files
```

### Manual Compilation

**Interactive Simulator:**
```bash
gcc -o simulator main.c memory_manager.c -lm
./simulator
```

**Unit Tests:**
```bash
gcc -o test_runner test.c memory_manager.c -lm
./test_runner
```

## Usage Examples

### Interactive Mode

```
===== MEMORY MANAGEMENT SIMULATOR =====
1. Allocate Memory (First Fit)
2. Allocate Memory (Best Fit)
3. Allocate Memory (Worst Fit)
4. Deallocate Memory
5. Compact Memory
6. Display Memory Layout
7. Display Statistics
8. Run Demo
9. Exit
```

### Sample Session

```
Enter your choice: 1
Enter size to allocate (bytes): 200
Enter process ID: 1
Successfully allocated 200 bytes for Process 1

===== MEMORY LAYOUT =====
Total Memory: 1024 bytes
Allocated: 200 bytes (19.5%)
Free: 824 bytes (80.5%)

Block Layout:
Block    Start        Size         Status          Process ID
---------------------------------------------------------
1        0            200          ALLOCATED       1
2        200          824          FREE            -1
---------------------------------------------------------

Enter your choice: 7
===== MEMORY STATISTICS =====
Total Allocations: 1
Failed Allocations: 0
Total Allocated: 200 bytes
Total Free: 824 bytes

Fragmentation Analysis:
Number of Free Blocks: 1
Largest Free Block: 824 bytes
Internal Fragmentation: 0.00%
Allocation Efficiency: 100.00%
============================
```

### Run Demo
Shows comparative analysis of all three strategies:
- Allocates multiple processes
- Deallocates a process
- Displays layout after deallocation
- Allocates again to show strategy differences

## Key Concepts Demonstrated

### Pointers & Linked Lists
- Dynamic memory allocation
- Pointer dereferencing and manipulation
- Linked list traversal and modification

### Memory Layout
- Contiguous memory regions
- Address calculation
- Block coalescing and splitting

### Low-Level Thinking
- Direct memory management
- Fragmentation analysis
- Compaction algorithms
- Efficiency tradeoffs

## Algorithm Complexity

| Operation | First Fit | Best Fit | Worst Fit |
|-----------|-----------|----------|-----------|
| Allocate  | O(n)      | O(n)     | O(n)      |
| Deallocate| O(n)      | O(n)     | O(n)      |
| Coalesce  | O(n)      | O(n)     | O(n)      |
| Compact   | O(n log n)| O(n log n)| O(n log n)|

*where n is the number of memory blocks*

## Testing

The project includes comprehensive unit tests covering:
- Memory manager initialization
- All three allocation strategies
- Deallocation and coalescing
- Memory limits and overflow
- Fragmentation analysis
- Memory compaction

Run tests with:
```bash
make test-run
```

## Learning Outcomes

Upon completing this project, you'll understand:

1. **Pointer Management**
   - Dynamic allocation and deallocation
   - Pointer arithmetic
   - Linked list structures

2. **Memory Layout**
   - How operating systems manage memory
   - Address space representation
   - Block metadata

3. **Algorithm Design**
   - Tradeoffs between different strategies
   - Optimization for different scenarios
   - Time vs space complexity

4. **Systems Programming**
   - Low-level memory operations
   - Process management simulation
   - Resource allocation patterns

## Future Enhancements

- Virtual memory simulation
- Paging and segmentation
- Buddy allocator implementation
- Performance benchmarking
- Visual memory diagram generation
- Multiple process states (blocked, ready, etc.)

## License

Educational use - MIT License

## Author

Memory Management Simulator - Educational Project
