# Quick Start Guide

## Compilation

### Using Makefile (Recommended)
```bash
cd "d:\Memory Management Simulator (C)"
make all              # Build everything
make run              # Run simulator
make test-run         # Run tests
```

### Manual Compilation
```bash
# Build simulator
gcc -Wall -Wextra -std=c99 -O2 -o simulator main.c memory_manager.c -lm

# Build tests
gcc -Wall -Wextra -std=c99 -O2 -o test_runner test.c memory_manager.c -lm

# Run
./simulator
./test_runner
```

## Interactive Simulator Usage

### Launch
```bash
./simulator
```

### Menu Options

1. **Allocate Memory (First Fit)**
   - Fast allocation from first suitable block
   - Example: `Size: 200, Process ID: 1`

2. **Allocate Memory (Best Fit)**
   - Optimizes memory utilization
   - Example: `Size: 300, Process ID: 2`

3. **Allocate Memory (Worst Fit)**
   - Maximizes free space fragmentation
   - Example: `Size: 250, Process ID: 3`

4. **Deallocate Memory**
   - Free memory from specific process
   - Example: `Process ID: 2`

5. **Compact Memory**
   - Eliminate internal fragmentation
   - Rearranges allocations

6. **Display Memory Layout**
   - Shows current memory state
   - Displays all blocks and their status

7. **Display Statistics**
   - Fragmentation metrics
   - Allocation efficiency
   - Free block analysis

8. **Run Demo**
   - Automated comparison of all strategies
   - Shows differences in allocation patterns

9. **Exit**
   - Clean shutdown

## Example Session

```
Memory Management Simulator initialized
Total Memory: 1024 bytes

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
=========================================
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

===== MEMORY MANAGEMENT SIMULATOR =====
Enter your choice: 2
Enter size to allocate (bytes): 300
Enter process ID: 2
Successfully allocated 300 bytes for Process 2

===== MEMORY LAYOUT =====
Total Memory: 1024 bytes
Allocated: 500 bytes (48.8%)
Free: 524 bytes (51.2%)

Block Layout:
Block    Start        Size         Status          Process ID
---------------------------------------------------------
1        0            200          ALLOCATED       1
2        200          300          ALLOCATED       2
3        500          524          FREE            -1
---------------------------------------------------------

===== MEMORY MANAGEMENT SIMULATOR =====
Enter your choice: 4
Enter process ID to deallocate: 1
Successfully deallocated memory for Process 1

===== MEMORY LAYOUT =====
Total Memory: 1024 bytes
Allocated: 300 bytes (29.3%)
Free: 724 bytes (70.7%)

Block Layout:
Block    Start        Size         Status          Process ID
---------------------------------------------------------
1        0            200          FREE            -1
2        200          300          ALLOCATED       2
3        500          524          FREE            -1
---------------------------------------------------------
Note: Free blocks merged/coalesced if adjacent
```

## Understanding Output

### Memory Layout Table

| Column | Meaning |
|--------|---------|
| Block | Sequential block number |
| Start | Memory address (byte offset) |
| Size | Block size in bytes |
| Status | ALLOCATED or FREE |
| Process ID | Owner process (-1 if free) |

### Statistics Metrics

**Fragmentation Analysis:**
- **Number of Free Blocks**: Count of fragmented regions
- **Largest Free Block**: Maximum contiguous free space
- **Internal Fragmentation**: Percentage of wasted space

**Allocation Efficiency:**
- **Success Rate**: % of successful allocations
- **Memory Utilization**: % of memory in use

## Strategy Comparison Cheat Sheet

| Aspect | First Fit | Best Fit | Worst Fit |
|--------|-----------|----------|-----------|
| Speed | Fastest | Slow | Slow |
| Memory Waste | High | Low | Medium |
| Fragmentation | High | High | Low |
| Best Use Case | Quick allocation | Efficiency | Variable sizes |
| OS Examples | Linux malloc | Some kernels | Academic |

## Common Tasks

### Compare Strategies
```
1. Choose option 8 (Run Demo)
2. Observe differences in memory layouts
3. Check statistics for each strategy
```

### Identify Fragmentation
```
1. Perform several allocations
2. Deallocate some processes
3. Choose option 7 (Display Statistics)
4. Look at "Number of Free Blocks" and "Internal Fragmentation %"
```

### Fix Fragmentation
```
1. Choose option 5 (Compact Memory)
2. Choose option 6 (Display Memory Layout)
3. Notice all allocations now contiguous
```

### Test Allocation Limits
```
1. Allocate until failure
2. Note the size that fails
3. Deallocate and try again
4. Verify coalescing worked
```

## Tips & Tricks

### Observe First Fit Behavior
1. Allocate 100 bytes (Process 1)
2. Allocate 150 bytes (Process 2)
3. Deallocate Process 1
4. Allocate 50 bytes (Process 3)
5. Notice: First Fit uses the 100-byte gap, not the large free space at end

### Observe Best Fit Behavior
1. Allocate 100 bytes (Process 1)
2. Allocate 50 bytes (Process 2)
3. Allocate 200 bytes (Process 3)
4. Deallocate all
5. Allocate: 150, 50, 75 (different order)
6. Notice: Best Fit creates minimal waste

### Observe Worst Fit Behavior
1. Create fragmentation (allocate/deallocate pattern)
2. Compare with First Fit using same operations
3. Notice: Worst Fit keeps larger fragments available

## File Structure

```
d:\Memory Management Simulator (C)\
├── memory_manager.h       # Core data structures & declarations
├── memory_manager.c       # Allocation algorithm implementations
├── main.c                 # Interactive simulator
├── test.c                 # Unit tests
├── Makefile               # Build configuration
├── README.md              # User guide
├── TECHNICAL.md           # Technical documentation
└── QUICKSTART.md          # This file
```

## API Reference (for extension)

### Initialize Manager
```c
MemoryManager* manager = memory_manager_init(1024);
```

### Allocate
```c
bool success = allocate_memory(manager, 256, process_id, FIRST_FIT);
```

### Deallocate
```c
bool freed = deallocate_memory(manager, process_id);
```

### Display
```c
display_memory_layout(manager);
display_statistics(manager);
```

### Cleanup
```c
memory_manager_destroy(manager);
```

## Troubleshooting

**Q: Allocation fails with plenty of free memory**
- A: External fragmentation - choose option 5 (Compact Memory)

**Q: Two free blocks not merging**
- A: They're not adjacent - separate allocated block between them

**Q: Why does First Fit fail when memory available?**
- A: Requested block larger than largest contiguous free block

**Q: How to reset to fresh state?**
- A: Exit (option 9) and re-run simulator

## Next Steps

1. **Study the code**: Read memory_manager.c for implementation details
2. **Review TECHNICAL.md**: Deep dive into algorithms
3. **Modify source**: Try implementing new features
4. **Extend functionality**: Add paging or virtual memory
5. **Benchmark**: Add performance metrics and timing

## Learning Resources

- **Pointer Concepts**: See memory_manager.h structures
- **Linked Lists**: Study block traversal in memory_manager.c
- **Low-level Memory**: Examine address calculations
- **Algorithms**: Compare strategy implementations
- **System Design**: Review manager initialization and cleanup

## Support

For issues or questions:
1. Check TECHNICAL.md for algorithm details
2. Review test.c for usage examples
3. Check memory layout display for current state
4. Enable debug output for detailed logging
