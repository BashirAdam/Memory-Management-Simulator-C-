# Project File Reference

## Complete Project Structure

```
d:\Memory Management Simulator (C)\
├── memory_manager.h           # Core header file
├── memory_manager.c           # Implementation
├── main.c                     # Interactive simulator
├── test.c                     # Unit tests
├── Makefile                   # Build system
├── README.md                  # Main documentation
├── QUICKSTART.md              # Quick reference
├── TECHNICAL.md               # Technical deep dive
├── LEARNING.md                # Educational guide
├── PROJECT_FILES.md           # This file
├── simulator.exe              # Compiled simulator (Windows)
├── test_runner.exe            # Compiled tests (Windows)
├── memory_manager.o           # Object file
└── [other build artifacts]
```

## File-by-File Guide

### Header Files

#### [memory_manager.h](memory_manager.h)
**Purpose:** Data structure definitions and function declarations

**Contains:**
- `MemoryBlock` structure - Represents a single memory block
- `MemoryManager` structure - Main manager object
- `AllocationStrategy` enum - FIRST_FIT, BEST_FIT, WORST_FIT
- Function declarations for all operations
- Type definitions (uint32_t, bool)

**Key Structs:**
```c
MemoryBlock {
    uint32_t start;
    uint32_t size;
    bool is_allocated;
    int process_id;
    MemoryBlock *next;
}

MemoryManager {
    uint32_t total_memory;
    MemoryBlock *free_list;
    uint32_t total_allocated;
    uint32_t allocation_count;
    uint32_t failed_allocations;
}
```

**Key Functions Declared:**
- `memory_manager_init()` - Create manager
- `memory_manager_destroy()` - Clean up
- `allocate_memory()` - Allocate with strategy
- `deallocate_memory()` - Free memory
- `compact_memory()` - Defragment
- Strategy finders: `find_first_fit()`, `find_best_fit()`, `find_worst_fit()`

### Implementation Files

#### [memory_manager.c](memory_manager.c) - ~300 lines
**Purpose:** Core allocation algorithms implementation

**What It Does:**
1. **Initialization** - Creates empty memory manager
2. **Allocation Strategies:**
   - `find_first_fit()` - Linear search, O(n) average
   - `find_best_fit()` - Full scan, O(n) worst case
   - `find_worst_fit()` - Full scan, O(n) worst case
3. **Block Operations:**
   - `allocate_memory()` - Main allocation dispatcher
   - Block splitting for unused space
4. **Deallocation:**
   - `deallocate_memory()` - Free blocks
   - Automatic coalescing of adjacent free blocks
5. **Compaction:**
   - `compact_memory()` - Eliminate internal fragmentation
6. **Display Functions:**
   - `display_memory_layout()` - ASCII visualization
   - `display_statistics()` - Fragmentation metrics
7. **Cleanup:**
   - `memory_manager_destroy()` - Free all memory

**Key Algorithms:**
- **First Fit:** Return first block >= size
- **Best Fit:** Return smallest block >= size
- **Worst Fit:** Return largest block >= size
- **Coalescing:** Merge adjacent free blocks after deallocation
- **Splitting:** Divide block if allocation smaller than block

**Dependencies:** Standard C library (stdlib.h, stdio.h, string.h)

#### [main.c](main.c) - ~200 lines
**Purpose:** Interactive command-line simulator

**Features:**
1. **Menu System:** 9 interactive options
2. **Allocation:** Interactive allocation with all 3 strategies
3. **Deallocation:** Free memory by process ID
4. **Visualization:** Display current memory layout
5. **Statistics:** Show fragmentation and efficiency metrics
6. **Demo Mode:** Automated comparison of strategies
7. **User Input:** Safe input handling with prompts

**Menu Options:**
1. First Fit allocation
2. Best Fit allocation
3. Worst Fit allocation
4. Deallocate by process ID
5. Compact memory
6. Display layout
7. Display statistics
8. Run demo
9. Exit

**Demo Functionality:**
- Compares all 3 strategies side-by-side
- Same allocation/deallocation sequence
- Shows different results
- Highlights fragmentation differences

**Key Functions:**
- `print_menu()` - Display options
- `run_demo()` - Automated comparison
- `main()` - Event loop

#### [test.c](test.c) - ~250 lines
**Purpose:** Comprehensive unit tests

**Test Coverage:**
1. **Initialization** - Manager creation
2. **First Fit** - Algorithm correctness
3. **Best Fit** - Optimal fit selection
4. **Worst Fit** - Largest block selection
5. **Deallocation** - Memory freeing
6. **Coalescing** - Adjacent block merging
7. **Memory Limits** - Overflow prevention
8. **Fragmentation** - External fragmentation analysis
9. **Compaction** - Defragmentation

**Testing Framework:**
- Uses C standard library assert()
- Validates preconditions and postconditions
- Tests edge cases
- Verifies memory accounting

**Running Tests:**
```bash
make test-run    # Via Makefile
./test_runner    # Direct execution
```

**Test Output:**
```
✓ Initialization test passed
✓ First Fit test passed
✓ Best Fit test passed
...
===== ALL TESTS PASSED =====
```

### Build Files

#### [Makefile](Makefile)
**Purpose:** Automated build system

**Targets:**
- `make all` - Build everything (simulator + tests)
- `make main` - Build simulator only
- `make test` - Build tests only
- `make run` - Build and run simulator
- `make test-run` - Build and run tests
- `make clean` - Remove all build artifacts

**Compiler:** GCC with flags:
- `-Wall` - All warnings
- `-Wextra` - Extra warnings
- `-std=c99` - C99 standard
- `-O2` - Optimization level 2
- `-lm` - Link math library

### Documentation Files

#### [README.md](README.md) - Overview & Guide
**Contains:**
- Feature overview
- Project structure
- Data structure definitions
- Building instructions
- Usage examples
- Key concepts
- Algorithm complexity
- Future enhancements

**Best For:** Getting started, understanding features

#### [QUICKSTART.md](QUICKSTART.md) - Fast Reference
**Contains:**
- Quick compilation steps
- Command-by-command examples
- Menu option explanations
- Output interpretation
- Strategy comparison table
- Troubleshooting
- Tips & tricks

**Best For:** Quick lookups, common tasks

#### [TECHNICAL.md](TECHNICAL.md) - Deep Technical Details
**Contains:**
- Architecture overview
- Detailed algorithm explanations
- Memory model visualization
- Block splitting mechanics
- Coalescing logic
- Fragmentation analysis
- Performance metrics
- Advanced topics
- Real-world patterns

**Best For:** Understanding internals, optimization

#### [LEARNING.md](LEARNING.md) - Educational Material
**Contains:**
- Pointer concepts
- Memory layout visualization
- Linked list details
- Dynamic allocation patterns
- Algorithm step-by-step walkthrough
- Fragmentation deep dive
- Code patterns to learn
- Debugging techniques
- Exercises

**Best For:** Learning programming concepts

#### [PROJECT_FILES.md](PROJECT_FILES.md) - This File
**Contains:** Reference guide to all project files

**Best For:** Understanding project organization

## File Statistics

| File | Type | Lines | Purpose |
|------|------|-------|---------|
| memory_manager.h | Header | ~70 | Definitions |
| memory_manager.c | Source | ~300 | Implementation |
| main.c | Source | ~200 | UI/Demo |
| test.c | Source | ~250 | Tests |
| Makefile | Build | ~30 | Compilation |
| README.md | Docs | ~200 | Overview |
| QUICKSTART.md | Docs | ~250 | Quick ref |
| TECHNICAL.md | Docs | ~400 | Details |
| LEARNING.md | Docs | ~400 | Education |
| PROJECT_FILES.md | Docs | ~300 | This reference |
| **Total** | | **~2,400** | Complete package |

## Build Artifacts

### Executables (Windows)
- `simulator.exe` - Interactive simulator
- `test_runner.exe` - Unit test suite

### Object Files
- `memory_manager.o` - Compiled module

## How Files Work Together

```
┌──────────────────────────────────────┐
│ HEADER FILES (Interface)             │
│ memory_manager.h                     │
└───────────┬──────────────────────────┘
            │ Defines structures & functions
            │
    ┌───────┴────────┬──────────────┬──────────────┐
    │                │              │              │
    ▼                ▼              ▼              ▼
┌─────────┐  ┌──────────────┐  ┌───────┐  ┌──────────┐
│ main.c  │  │memory_mgr.c  │  │test.c │  │Makefile  │
│(UI)     │  │(Core Logic)  │  │(Tests)│  │(Build)   │
└─────────┘  └──────────────┘  └───────┘  └──────────┘
    │                │              │
    └────────┬───────┴──────────────┘
             │ Compilation
             ▼
    ┌─────────────────┐
    │ Executables     │
    │ simulator.exe   │
    │ test_runner.exe │
    └─────────────────┘
```

## For Different Audiences

**If you want to...**

- **Run the simulator:** Use `QUICKSTART.md` + run simulator
- **Understand concepts:** Read `LEARNING.md` + code
- **Deep dive algorithms:** Study `TECHNICAL.md` + memory_manager.c
- **Extend the project:** Read header file + implementation
- **Debug issues:** Use test.c as reference + TECHNICAL.md
- **Learn C programming:** Study memory_manager.c + LEARNING.md
- **Understand data structures:** Review header file + test.c

## File Dependencies

```
memory_manager.h
├── Included by: memory_manager.c, main.c, test.c
└── Requires: <stdint.h>, <stdbool.h>

memory_manager.c
├── Includes: memory_manager.h
├── Requires: <stdlib.h>, <stdio.h>, <string.h>
└── Used by: main.c, test.c (via compilation)

main.c
├── Includes: memory_manager.h
├── Requires: <stdio.h>, <stdlib.h>, <string.h>
└── Compiled with: memory_manager.c

test.c
├── Includes: memory_manager.h
├── Requires: <stdio.h>, <stdlib.h>, <assert.h>
└── Compiled with: memory_manager.c
```

## Version Information

- **Language:** C (C99 standard)
- **Compiler:** GCC (any recent version)
- **Platform:** Windows/Linux/macOS
- **Dependencies:** Standard C library only
- **Memory Model:** 32-bit addresses (uint32_t)

## Key Achievements

This project demonstrates:
1. ✓ Pointer manipulation and linked lists
2. ✓ Dynamic memory management
3. ✓ Algorithm implementation and comparison
4. ✓ Systems programming concepts
5. ✓ Test-driven development
6. ✓ Low-level memory operations
7. ✓ Data structure design
8. ✓ Performance analysis

## Getting Started Checklist

- [ ] Read README.md for overview
- [ ] Read QUICKSTART.md for quick start
- [ ] Compile: `make all`
- [ ] Run tests: `make test-run`
- [ ] Run simulator: `make run`
- [ ] Try demo (option 8)
- [ ] Read TECHNICAL.md for details
- [ ] Review memory_manager.c for implementation
- [ ] Study LEARNING.md for concepts
- [ ] Modify and extend!

## Next Steps

1. **Understand**: Read documentation
2. **Explore**: Run simulator with different inputs
3. **Learn**: Study code and learning materials
4. **Experiment**: Modify code and see effects
5. **Extend**: Add new features
6. **Master**: Implement new allocators

---

**This comprehensive project teaches memory management, pointers, linked lists, and systems programming through a practical, runnable implementation!**
