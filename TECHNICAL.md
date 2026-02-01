# Memory Management Simulator - Technical Documentation

## Architecture Overview

### System Design

The Memory Management Simulator uses a **linked list** to represent memory blocks, where each block maintains:
- **Start address** - Position in memory
- **Size** - Block capacity
- **Allocation status** - Whether the block is in use
- **Process ID** - Owner process identifier
- **Next pointer** - Link to adjacent block

### Memory Model

```
Total Memory: 1024 bytes

Initial State:
┌─────────────────────────────────────────┐
│  FREE BLOCK (1024 bytes)                │
└─────────────────────────────────────────┘

After: Allocate 200 bytes (Process 1)
┌──────────────┬──────────────────────────┐
│ ALLOCATED    │ FREE                     │
│ 200 bytes    │ 824 bytes                │
│ (PID: 1)     │                          │
└──────────────┴──────────────────────────┘

After: Allocate 300 bytes (Process 2)
┌──────────────┬──────────────┬───────────┐
│ ALLOCATED    │ ALLOCATED    │ FREE      │
│ 200 bytes    │ 300 bytes    │ 524 bytes │
│ (PID: 1)     │ (PID: 2)     │           │
└──────────────┴──────────────┴───────────┘
```

## Allocation Strategies Detailed

### 1. First Fit Algorithm

**Search Strategy:** Linear scan from beginning

```c
MemoryBlock* find_first_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *current = manager->free_list;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size) {
            return current;  // Found first suitable block
        }
        current = current->next;
    }
    return NULL;
}
```

**Characteristics:**
- **Speed:** O(1) average case (quick find)
- **Fragmentation:** High (leaves small gaps)
- **Memory Utilization:** Low (wastes space)
- **Best For:** Quick allocation, low overhead systems

**Example:**
```
Memory State: [FREE 100][ALLOCATED 200][FREE 300][ALLOCATED 100][FREE 300]

Allocating 150 bytes:
→ First block (100 bytes): Too small
→ Second block: Allocated, skip
→ Third block (300 bytes): Large enough! ✓ USE THIS

Result: [FREE 100][ALLOCATED 200][ALLOCATED 150][FREE 150][ALLOCATED 100][FREE 300]
```

### 2. Best Fit Algorithm

**Search Strategy:** Find smallest block that fits

```c
MemoryBlock* find_best_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *best = NULL;
    MemoryBlock *current = manager->free_list;
    uint32_t best_size = UINT32_MAX;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size 
            && current->size < best_size) {
            best = current;
            best_size = current->size;
        }
        current = current->next;
    }
    return best;
}
```

**Characteristics:**
- **Speed:** O(n) (must scan all blocks)
- **Fragmentation:** Medium (minimal wasted space per allocation)
- **Memory Utilization:** High (good space efficiency)
- **Best For:** Memory-constrained systems

**Example:**
```
Memory State: [FREE 100][ALLOCATED 200][FREE 300][ALLOCATED 100][FREE 500]

Allocating 150 bytes:
→ First block (100 bytes): Too small
→ Third block (300 bytes): Fits
→ Fifth block (500 bytes): Fits

Best fit: Choose 300 bytes (smallest that fits)

Result: [FREE 100][ALLOCATED 200][ALLOCATED 150][FREE 150][ALLOCATED 100][FREE 500]
```

### 3. Worst Fit Algorithm

**Search Strategy:** Find largest block available

```c
MemoryBlock* find_worst_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *worst = NULL;
    MemoryBlock *current = manager->free_list;
    uint32_t worst_size = 0;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size 
            && current->size > worst_size) {
            worst = current;
            worst_size = current->size;
        }
        current = current->next;
    }
    return worst;
}
```

**Characteristics:**
- **Speed:** O(n) (scan all blocks)
- **Fragmentation:** Low (leaves large fragments for future allocation)
- **Memory Utilization:** Medium
- **Best For:** Variable-sized allocation patterns

**Example:**
```
Memory State: [FREE 100][ALLOCATED 200][FREE 300][ALLOCATED 100][FREE 500]

Allocating 150 bytes:
→ First block (100 bytes): Too small
→ Third block (300 bytes): Fits
→ Fifth block (500 bytes): Fits, and it's the LARGEST

Result: [FREE 100][ALLOCATED 200][FREE 300][ALLOCATED 100][ALLOCATED 150][FREE 350]
```

## Memory Operations

### Block Splitting

When allocating memory smaller than a free block:

```c
if (block->size > size) {
    MemoryBlock *new_block = malloc(sizeof(MemoryBlock));
    
    // Create remainder block
    new_block->start = block->start + size;
    new_block->size = block->size - size;
    new_block->is_allocated = false;
    new_block->next = block->next;
    
    // Update current block
    block->next = new_block;
    block->size = size;
    block->is_allocated = true;
}
```

**Before:**
```
┌──────────────────────────────────┐
│ FREE (500 bytes)                 │
└──────────────────────────────────┘
```

**After Allocating 150 bytes:**
```
┌──────────────┬──────────────────┐
│ ALLOCATED    │ FREE             │
│ 150 bytes    │ 350 bytes        │
└──────────────┴──────────────────┘
```

### Block Coalescing

Automatically merge adjacent free blocks when deallocating:

```c
// Coalesce adjacent free blocks
current = manager->free_list;
while (current != NULL && current->next != NULL) {
    if (!current->is_allocated && !current->next->is_allocated) {
        // Merge blocks
        current->size += current->next->size;
        MemoryBlock *temp = current->next;
        current->next = current->next->next;
        free(temp);
    } else {
        current = current->next;
    }
}
```

**Before Deallocation:**
```
[ALLOCATED 200][ALLOCATED 300][FREE 100][ALLOCATED 200]
```

**After Deallocating Process 2 (300 bytes):**
```
[ALLOCATED 200][FREE 300][FREE 100][ALLOCATED 200]
                       ↓
[ALLOCATED 200][FREE 400][ALLOCATED 200]  ← Coalesced!
```

### Memory Compaction

Rearrange memory to eliminate internal fragmentation:

```c
void compact_memory(MemoryManager *manager) {
    uint32_t current_pos = 0;
    MemoryBlock *block = manager->free_list;

    // Move all allocated blocks to start
    while (block != NULL) {
        if (block->is_allocated) {
            block->start = current_pos;
            current_pos += block->size;
        }
        block = block->next;
    }

    // All free space moves to end
    block = manager->free_list;
    while (block != NULL) {
        if (!block->is_allocated) {
            block->start = current_pos;
        }
        block = block->next;
    }
}
```

**Before Compaction:**
```
[ALLOC 100][FREE 50][ALLOC 150][FREE 100][ALLOC 200][FREE 624]
```

**After Compaction:**
```
[ALLOC 100][ALLOC 150][ALLOC 200][FREE 774]
```

## Fragmentation Analysis

### Internal Fragmentation
Wasted space **within** allocated blocks (due to splitting)
```
Formula: Waste = (Block_Size - Requested_Size) / Block_Size
```

### External Fragmentation
Wasted space due to scattered free blocks that can't be used
```
Formula: Fragmentation = 1 - (Largest_Free_Block / Total_Free_Space)
```

**Example:**
```
Total Memory: 1000 bytes
Allocated: 400 bytes
Free: 600 bytes

Free blocks: [100][50][200][250]
Largest: 250 bytes

Fragmentation = 1 - (250/600) = 58.33%

This means 58% of free space is unusable due to fragmentation!
```

## Efficiency Metrics

### Success Rate
```
Success_Rate = (Successful_Allocations / Total_Attempts) × 100%
```

### Memory Utilization
```
Utilization = (Allocated_Memory / Total_Memory) × 100%
```

### Fragmentation Index
```
Index = (Number_of_Free_Blocks - 1) × 100% / Total_Blocks
```

Lower is better (less fragmented).

## Performance Comparison

### Time Complexity
| Operation | Time | Notes |
|-----------|------|-------|
| First Fit | O(n) | Average O(1), worst O(n) |
| Best Fit | O(n) | Always scans all blocks |
| Worst Fit | O(n) | Always scans all blocks |
| Coalesce | O(n) | Linear pass through list |
| Deallocate | O(n) | Deallocate + coalesce |

### Space Complexity
| Component | Space |
|-----------|-------|
| Each block | O(1) |
| Free list | O(n) |
| Overall | O(n) |

### Real-World Tradeoffs

**First Fit:**
- ✓ Fastest
- ✗ Most fragmentation
- Use: Embedded systems, real-time

**Best Fit:**
- ✓ Best memory efficiency
- ✗ Slower, external fragmentation
- Use: Server systems, workstations

**Worst Fit:**
- ✓ Keeps large blocks available
- ✗ Slow, moderate fragmentation
- Use: Variable workloads

## Advanced Topics

### Virtual Memory Integration
Could extend to support paging:
- Page table mapping
- Virtual-to-physical translation
- Demand paging simulation

### Multi-level Allocation
Implement hierarchical memory:
- Level 1: Physical memory
- Level 2: Swap space
- Level 3: Virtual memory

### Buddy Allocator
Binary tree-based approach:
- Powers of 2 sizes
- O(log n) allocation
- Minimal fragmentation

## Usage Patterns

### Pattern 1: Long-lived Objects
```c
// Server allocating persistent connections
allocate_memory(manager, 4096, 101, BEST_FIT);
allocate_memory(manager, 4096, 102, BEST_FIT);
allocate_memory(manager, 4096, 103, BEST_FIT);
// Keep allocated for session duration
deallocate_memory(manager, 101);  // Only after disconnect
```

### Pattern 2: Temporary Allocations
```c
// Buffer for processing
allocate_memory(manager, 1024, 1, FIRST_FIT);
// Use buffer
deallocate_memory(manager, 1);  // Immediate release
```

### Pattern 3: Variable-sized Requests
```c
// Different request sizes
allocate_memory(manager, 256, 1, WORST_FIT);   // Keep large blocks free
allocate_memory(manager, 512, 2, WORST_FIT);
allocate_memory(manager, 128, 3, WORST_FIT);
```

## Debugging Tips

### Detecting Memory Leaks
```c
// If allocated ≠ freed, memory is leaked
if (manager->total_allocated > 0 && no_processes_active) {
    printf("WARNING: Memory leak detected!\n");
}
```

### Identifying Fragmentation
```c
// High fragmentation when:
if (free_blocks > 5 && largest_block < total_free * 0.5) {
    printf("Consider compaction\n");
}
```

### Tracing Allocations
Enable detailed logging:
```c
#define DEBUG_ALLOC 1

#if DEBUG_ALLOC
printf("Allocating %u bytes with PID %d\n", size, process_id);
#endif
```

## References

### Classic Algorithms
- Knuth: "The Art of Computer Programming" (Volume 1)
- Silberschatz, Galvin: "Operating System Concepts"

### Related Concepts
- Dynamic memory allocation
- Garbage collection
- Memory pools and arenas
- Slab allocation

