# Memory Management Simulator - Complete Implementation

## Project Summary

A fully functional **Memory Management Simulator** written in C that demonstrates three allocation strategies: **First Fit**, **Best Fit**, and **Worst Fit**. This is a complete educational project teaching pointer management, memory layout, low-level thinking, and algorithm design.

## What You Get

### 4 Core Implementation Files
1. **memory_manager.h** - Data structures & function declarations
2. **memory_manager.c** - Three allocation algorithms + utilities
3. **main.c** - Interactive menu-driven simulator
4. **test.c** - Comprehensive unit tests

### 5 Documentation Files
1. **README.md** - Feature overview and usage guide
2. **QUICKSTART.md** - Quick reference and examples
3. **TECHNICAL.md** - Deep technical documentation
4. **LEARNING.md** - Educational material and concepts
5. **PROJECT_FILES.md** - File reference guide

### Build System
- **Makefile** - Automated compilation and execution

### Compiled Executables
- **simulator.exe** - Interactive simulator (Windows)
- **test_runner.exe** - Unit tests (Windows)

## Core Features Implemented

### ✓ Three Allocation Strategies
- **First Fit** - Fastest (O(n) average), high fragmentation
- **Best Fit** - Optimal fit (O(n)), medium fragmentation
- **Worst Fit** - Largest block (O(n)), low fragmentation

### ✓ Memory Operations
- Allocate memory with chosen strategy
- Deallocate memory by process ID
- Automatic coalescing of adjacent free blocks
- Memory compaction (eliminate fragmentation)
- Block splitting for efficient space use

### ✓ Visualization & Analysis
- Memory layout display (ASCII table)
- Fragmentation analysis
- Allocation efficiency metrics
- Free space statistics
- Success/failure tracking

### ✓ Testing & Verification
- 9 comprehensive unit tests
- Initialization verification
- Algorithm correctness tests
- Edge case handling
- Memory limit validation

### ✓ Interactive Features
- Menu-driven interface
- User input handling
- Demo mode (strategy comparison)
- Real-time statistics
- Graceful error handling

## Key Data Structures

### MemoryBlock
```c
typedef struct MemoryBlock {
    uint32_t start;           // Start address
    uint32_t size;            // Block size
    bool is_allocated;        // Allocation status
    int process_id;           // Process owner
    struct MemoryBlock *next; // Linked list
} MemoryBlock;
```

### MemoryManager
```c
typedef struct {
    uint32_t total_memory;
    MemoryBlock *free_list;
    uint32_t total_allocated;
    uint32_t allocation_count;
    uint32_t failed_allocations;
} MemoryManager;
```

## Key Algorithms

### First Fit
```
for each block in free_list:
    if block is free AND block.size >= required_size:
        return block  # Use immediately
return NULL  # Not found
```
**Time: O(1) avg, O(n) worst | Space: O(1)**

### Best Fit
```
best = NULL, best_size = infinity
for each block in free_list:
    if block is free AND block.size >= required_size:
        if block.size < best_size:
            best = block
            best_size = block.size
return best
```
**Time: O(n) | Space: O(1)**

### Worst Fit
```
worst = NULL, worst_size = 0
for each block in free_list:
    if block is free AND block.size >= required_size:
        if block.size > worst_size:
            worst = block
            worst_size = block.size
return worst
```
**Time: O(n) | Space: O(1)**

### Coalescing
```
for each block in free_list:
    if block is free AND next is free:
        block.size += next.size
        block.next = next.next
        free(next)
```
**Automatically merges adjacent free blocks**

## Skills Demonstrated

### ✓ C Programming
- Dynamic memory allocation (malloc/free)
- Pointer manipulation and arithmetic
- Struct definitions and usage
- Linked list implementation
- Function pointers and callbacks
- Type definitions (typedef)

### ✓ Data Structures
- Linked lists (creation, traversal, modification)
- Node allocation and deallocation
- Pointer-based traversal
- Self-referential structures

### ✓ Memory Management
- Heap allocation strategies
- Address calculation
- Block metadata
- Memory layout understanding
- Fragmentation analysis

### ✓ Algorithm Design
- Multiple strategy implementations
- Algorithm comparison
- Time/space complexity analysis
- Edge case handling
- Efficiency optimization

### ✓ Systems Programming
- Low-level memory operations
- Process simulation
- Resource allocation
- Defragmentation
- Memory accounting

### ✓ Testing & Debugging
- Unit testing (assert-based)
- Edge case validation
- Memory consistency checks
- State verification
- Error handling

## How to Use

### 1. Compile
```bash
cd "d:\Memory Management Simulator (C)"
make all
```

### 2. Run Simulator
```bash
make run
# or
./simulator.exe
```

### 3. Run Tests
```bash
make test-run
# or
./test_runner.exe
```

### 4. Interactive Usage
- Choose option 8 to see automated demo
- Choose options 1-3 for manual allocation
- Choose option 4 for deallocation
- Choose options 6-7 for visualization
- Choose option 5 for compaction

## Example Session

```
Enter your choice: 8

===== RUNNING DEMONSTRATION =====

--- FIRST FIT ALLOCATION ---
Allocated 200 bytes for Process 1
Allocated 300 bytes for Process 2
Allocated 150 bytes for Process 3

===== MEMORY LAYOUT =====
Total Memory: 1024 bytes
Allocated: 650 bytes (63.5%)
Free: 374 bytes (36.5%)

Block Layout:
Block    Start        Size         Status          Process ID
---------------------------------------------------------
1        0            200          ALLOCATED       1
2        200          300          ALLOCATED       2
3        500          150          ALLOCATED       3
4        650          374          FREE            -1
---------------------------------------------------------

Deallocated Process 2
Allocated 250 bytes for Process 4 (First Fit)

===== MEMORY LAYOUT =====
Block    Start        Size         Status          Process ID
---------------------------------------------------------
1        0            200          ALLOCATED       1
2        200          250          ALLOCATED       4
3        450          50           FREE            -1
4        500          150          ALLOCATED       3
5        650          374          FREE            -1
---------------------------------------------------------

===== MEMORY STATISTICS =====
Total Allocations: 4
Failed Allocations: 0
Total Allocated: 600 bytes
Total Free: 424 bytes

Fragmentation Analysis:
Number of Free Blocks: 2
Largest Free Block: 374 bytes
Internal Fragmentation: 11.85%
Allocation Efficiency: 100.00%
============================
```

## Project Statistics

| Metric | Value |
|--------|-------|
| Total Lines of Code | 2,400+ |
| Header Files | 1 |
| Source Files | 3 |
| Test Cases | 9 |
| Documentation Pages | 5 |
| Functions Implemented | 15+ |
| Allocation Strategies | 3 |
| Memory Operations | 6 |

## Learning Outcomes

After completing this project, you'll understand:

1. **Pointers** - Dynamic data structures via pointers
2. **Memory Layout** - How memory is organized and addressed
3. **Linked Lists** - Creation, traversal, modification
4. **Algorithms** - Compare different allocation strategies
5. **Fragmentation** - Why and how it occurs
6. **Optimization** - Time vs space tradeoffs
7. **Systems Programming** - Low-level resource management
8. **Testing** - Verification and validation

## File Organization

```
Memory Management Simulator (C)/
├── Core Implementation (3 files)
│   ├── memory_manager.h
│   ├── memory_manager.c
│   └── main.c
│
├── Testing (1 file)
│   └── test.c
│
├── Build System (1 file)
│   └── Makefile
│
├── Documentation (5 files)
│   ├── README.md
│   ├── QUICKSTART.md
│   ├── TECHNICAL.md
│   ├── LEARNING.md
│   └── PROJECT_FILES.md
│
├── Executables (2 files)
│   ├── simulator.exe
│   └── test_runner.exe
│
└── Build Artifacts (1 file)
    └── memory_manager.o
```

## Documentation Guide

| Document | For | Read First |
|----------|-----|-----------|
| README.md | Overview | ✓ |
| QUICKSTART.md | Quick reference | ✓ |
| TECHNICAL.md | Algorithm details | After README |
| LEARNING.md | Educational content | After QUICKSTART |
| PROJECT_FILES.md | File reference | As needed |

## System Requirements

- **Compiler:** GCC (any recent version)
- **Language:** C (C99 standard)
- **Platform:** Windows, Linux, macOS
- **Memory:** < 1 MB
- **Disk:** ~500 KB
- **Dependencies:** Standard C library only

## Performance Characteristics

| Operation | Complexity | Notes |
|-----------|-----------|-------|
| Allocate (FF) | O(n) avg | O(1) best, O(n) worst |
| Allocate (BF) | O(n) | Scans all blocks |
| Allocate (WF) | O(n) | Scans all blocks |
| Deallocate | O(n) | Deallocate + coalesce |
| Coalesce | O(n) | Linear pass |
| Compact | O(n log n) | Sort + reorganize |

## Common Tasks

### Compare Strategies
```bash
./simulator.exe
Choose: 8 (Run Demo)
```

### Test Allocation
```bash
./simulator.exe
Choose: 1 (First Fit)
Enter size: 200
Enter PID: 1
Choose: 6 (Display Layout)
```

### Fix Fragmentation
```bash
./simulator.exe
Choose: 5 (Compact Memory)
Choose: 6 (Display Layout)
```

## Extension Ideas

- Virtual memory simulation
- Paging/segmentation
- Buddy allocator
- Slab allocator
- Performance benchmarking
- Visual memory diagrams
- Process state machine
- Multi-threaded allocation

## References

- **Operating Systems:** Silberschatz, Galvin, Gagne
- **The Art of CS:** Knuth, Volume 1
- **Modern Operating Systems:** Tanenbaum
- **Advanced Programming in UNIX:** Stevens, Rago

## Getting Help

1. **Compilation Issues:** Check Makefile, compiler version
2. **Allocation Fails:** Run demo to see expected behavior
3. **Algorithm Questions:** Read TECHNICAL.md
4. **Concept Questions:** Read LEARNING.md
5. **Code Issues:** Check test.c for examples

## Summary

This is a **complete, working implementation** of a memory management simulator teaching:
- ✓ Three allocation strategies
- ✓ Memory fragmentation concepts
- ✓ Pointer and linked list usage
- ✓ Low-level memory operations
- ✓ Algorithm design and analysis
- ✓ Test-driven development

**Ready to use, learn from, and extend!**

---

**Start with:** `make test-run` to verify everything works, then `make run` to explore interactively!
