# Memory Management Simulator - Visual Reference

## Memory Layout Diagrams

### Basic Memory Model

```
┌─────────────────────────────────────────────────────────────┐
│ Total Memory: 1024 bytes                                    │
├─────────────────────────────────────────────────────────────┤
│                                                               │
│  Address 0x0000                    Address 0x0400            │
│  │                                 │                         │
│  0                                 1024                      │
│  ├──────────────────────────────────────────────────────────┤
│  │                    Contiguous Bytes                       │
│  └──────────────────────────────────────────────────────────┘
│                                                               │
└─────────────────────────────────────────────────────────────┘
```

### Memory with Allocations

```
Scenario 1: Initial State
┌──────────────────────────────────────────────────────────────┐
│ FREE (1024 bytes)                                            │
└──────────────────────────────────────────────────────────────┘

Scenario 2: After Allocating 200 bytes (Process 1)
┌────────────────────┬─────────────────────────────────────────┐
│ ALLOCATED (200)    │ FREE (824)                              │
│ Process 1          │                                         │
└────────────────────┴─────────────────────────────────────────┘

Scenario 3: After Allocating 300 bytes (Process 2)
┌────────────────────┬─────────────────────┬───────────────────┐
│ ALLOCATED (200)    │ ALLOCATED (300)     │ FREE (524)        │
│ Process 1          │ Process 2           │                   │
└────────────────────┴─────────────────────┴───────────────────┘

Scenario 4: After Deallocating Process 1
┌────────────────────┬─────────────────────┬───────────────────┐
│ FREE (200)         │ ALLOCATED (300)     │ FREE (524)        │
│                    │ Process 2           │                   │
└────────────────────┴─────────────────────┴───────────────────┘
Note: Adjacent free blocks remain separate until coalesced

Scenario 5: After Coalescing
┌────────────────────────────────┬─────────────────────────────┐
│ FREE (200)         COALESCED   │ ALLOCATED (300)             │
│ (no longer merged)             │ Process 2                   │
└────────────────────────────────┴─────────────────────────────┘
```

## Allocation Strategy Comparison

### First Fit Example

```
Memory State:  [FREE 100][ALLOC 200][FREE 300][ALLOC 100][FREE 400]
               Block 1   Block 2      Block 3   Block 4   Block 5

Request: Allocate 150 bytes

Scan Process:
├─ Block 1 (FREE, 100 bytes) → 100 < 150 ✗
├─ Block 2 (ALLOCATED) → Skip
├─ Block 3 (FREE, 300 bytes) → 300 >= 150 ✓ USE THIS!

Result: [FREE 100][ALLOC 200][ALLOC 150][FREE 150][ALLOC 100][FREE 400]
                                                    ^
                                                Wasted space
```

### Best Fit Example

```
Memory State:  [FREE 100][ALLOC 200][FREE 300][ALLOC 100][FREE 400]
               Block 1   Block 2      Block 3   Block 4   Block 5

Request: Allocate 150 bytes

Scan Process:
├─ Block 1 (FREE, 100) → Too small
├─ Block 2 (ALLOCATED) → Skip
├─ Block 3 (FREE, 300) → Fits (save: size=300)
├─ Block 4 (ALLOCATED) → Skip
├─ Block 5 (FREE, 400) → Fits (save: size=300 is better than 400)

Best = Block 3 (300 bytes, smallest that fits)

Result: [FREE 100][ALLOC 200][ALLOC 150][FREE 150][ALLOC 100][FREE 400]
                                                    ^
                                                Wasted space (same!)

But: If next request is 250 bytes
FF: Fails (no block >= 250)
BF: Succeeds! (block 5 has 400)
```

### Worst Fit Example

```
Memory State:  [FREE 100][ALLOC 200][FREE 300][ALLOC 100][FREE 400]
               Block 1   Block 2      Block 3   Block 4   Block 5

Request: Allocate 150 bytes

Scan Process:
├─ Block 1 (FREE, 100) → Too small
├─ Block 2 (ALLOCATED) → Skip
├─ Block 3 (FREE, 300) → Fits (save: size=300)
├─ Block 4 (ALLOCATED) → Skip
├─ Block 5 (FREE, 400) → Fits (save: size=400, LARGER!)

Worst = Block 5 (400 bytes, largest available)

Result: [FREE 100][ALLOC 200][FREE 300][ALLOC 100][ALLOC 150][FREE 250]
                                                                ^
                                                        Large gap remains
                                                     (better for future!)
```

## Linked List Structure

### Visual Representation

```
MemoryBlock A          MemoryBlock B          MemoryBlock C
┌──────────────┐      ┌──────────────┐      ┌──────────────┐
│ start: 0     │      │ start: 200   │      │ start: 500   │
├──────────────┤      ├──────────────┤      ├──────────────┤
│ size: 200    │      │ size: 300    │      │ size: 524    │
├──────────────┤      ├──────────────┤      ├──────────────┤
│ allocated:Y  │      │ allocated:Y  │      │ allocated:N  │
├──────────────┤      ├──────────────┤      ├──────────────┤
│ process_id:1 │      │ process_id:2 │      │ process_id:-1│
├──────────────┤      ├──────────────┤      ├──────────────┤
│ *next ───────┼──────→*next ───────┼──────→*next ────────→ NULL
└──────────────┘      └──────────────┘      └──────────────┘
    ↑
manager->free_list
```

### Traversal Pattern

```
Start at head
│
▼
MemoryBlock* current = manager->free_list;

while (current != NULL) {
    Process current->data
    │
    ▼
    current = current->next;  ← Move to next
}

NULL (Stop)
```

## Fragmentation Visualization

### No Fragmentation
```
Memory: [ALLOC 200][ALLOC 300][ALLOC 200][FREE 324]
         
Free blocks: 1
Largest: 324
Fragmentation: 0%

All free space is contiguous ✓
```

### External Fragmentation
```
Memory: [ALLOC 100][FREE 50][ALLOC 150][FREE 50][ALLOC 200][FREE 424]

Free blocks: 3
Largest: 424
Fragmentation Index: ((3-1)/3) * 100 = 67%

Many small free blocks scattered
Request for 100: SUCCESS (use block 3)
Request for 200: FAILS! (no contiguous 200)
```

### After Compaction
```
BEFORE:
[ALLOC 100][FREE 50][ALLOC 150][FREE 50][ALLOC 200][FREE 424]

AFTER (compacted):
[ALLOC 100][ALLOC 150][ALLOC 200][FREE 574]
                                  ↑
                            All free space now contiguous!
```

## Block Splitting Visualization

### Concept

```
Original Block:
┌─────────────────────────────────────────┐
│ FREE Block (500 bytes)                  │
│ Start: 0, Size: 500                     │
└─────────────────────────────────────────┘

Request: Allocate 200 bytes

Split Operation:
                        Split point (200)
                        │
┌────────────────────────┼──────────────────────────┐
│ ALLOCATED (200)        │ FREE (300)               │
│ Start: 0, Size: 200    │ Start: 200, Size: 300   │
└────────────────────────┴──────────────────────────┘

Result:
- Block A: [ALLOCATED, start=0, size=200]
- Block B: [FREE, start=200, size=300]
- Block A->next points to Block B
```

## Coalescing Visualization

### Concept

```
Before Deallocation:
[ALLOC A][ALLOC B][FREE C][ALLOC D][FREE E]

After Deallocating B:
[FREE A][FREE C][ALLOC D][FREE E]
        ↑───────────────────↑
    Adjacent free blocks!

After Coalescing A+C:
[FREE (A+C)][ALLOC D][FREE E]
   ↑
Combined block!
```

### Linked List Update

```
Before Coalesce:
Block A → Block C → Block D
next       next      next

Coalescing A and C:
1. A.size = A.size + C.size     (200 + 100 = 300)
2. A.next = C.next               (Point A to D)
3. free(C)                        (Release C metadata)

After:
Block A (size=300) → Block D
   next
```

## Memory Manager State Machine

```
┌─────────────────┐
│  Initialized    │
│  1024 free      │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Allocate 200   │
│  Process 1      │
└────────┬────────┘
         │
         ▼
┌─────────────────┐          ┌──────────────────┐
│  200 allocated  │ ◄──────  │  Allocate 300    │
│  824 free       │          │  Process 2       │
└────────┬────────┘          └──────────────────┘
         │
         ▼
┌─────────────────┐
│  500 allocated  │
│  524 free       │
└────────┬────────┘
         │
         ▼
┌─────────────────┐          ┌──────────────────┐
│  Deallocate P1  │ ◄──────  │  Coalesce        │
│  300 allocated  │          │  (if adjacent)   │
│  724 free       │          └──────────────────┘
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Compact        │
│  (eliminate     │
│   fragmentation)│
└─────────────────┘
```

## Performance Comparison Chart

```
Strategy Comparison (1024 bytes, same operations)

First Fit Results:
Memory Layout: [ALLOC][FREE][ALLOC][FREE][ALLOC][FREE]
Fragmentation: ████░░░░░░░ 45%
Efficiency:    ██████░░░░░ 67%

Best Fit Results:
Memory Layout: [ALLOC][ALLOC][ALLOC][FREE]
Fragmentation: ░░░░░░░░░░░░ 0%
Efficiency:    ███████░░░░░ 78%

Worst Fit Results:
Memory Layout: [ALLOC][FREE][ALLOC][FREE][ALLOC][FREE]
Fragmentation: ███░░░░░░░░░ 25%
Efficiency:    ██████░░░░░░ 68%

Legend: █ = Good, ░ = Bad
```

## Algorithm Flowchart

### First Fit

```
START
  │
  ▼
[Allocate memory with size S]
  │
  ▼
current = head
  │
  ▼
while current != NULL
  │
  ├─ Is current free? YES → Is size >= S? YES → RETURN current
  │                    NO  │
  │                        └─ Move to next
  │
  └─ Move to next
  │
  ▼
NULL reached
  │
  ▼
RETURN NULL (Failed)
```

### Best Fit

```
START
  │
  ▼
[Allocate memory with size S]
  │
  ▼
best = NULL
best_size = INFINITY
current = head
  │
  ▼
while current != NULL
  │
  ├─ Is current free? YES → Is size >= S? YES → Is size < best_size?
  │                                              │
  │                                         YES  ▼
  │                                         best = current
  │                                         best_size = size
  │
  └─ Move to next
  │
  ▼
NULL reached
  │
  ▼
RETURN best
```

### Worst Fit

```
START
  │
  ▼
[Allocate memory with size S]
  │
  ▼
worst = NULL
worst_size = 0
current = head
  │
  ▼
while current != NULL
  │
  ├─ Is current free? YES → Is size >= S? YES → Is size > worst_size?
  │                                              │
  │                                         YES  ▼
  │                                         worst = current
  │                                         worst_size = size
  │
  └─ Move to next
  │
  ▼
NULL reached
  │
  ▼
RETURN worst
```

## Time Complexity Comparison

```
┌─────────┬──────────┬──────────┬──────────┐
│ Op      │ First    │ Best     │ Worst    │
├─────────┼──────────┼──────────┼──────────┤
│Allocate │ O(n)avg  │ O(n)     │ O(n)     │
│Dealloc  │ O(n)     │ O(n)     │ O(n)     │
│Coalesce │ O(n)     │ O(n)     │ O(n)     │
│Compact  │ O(nlogn) │ O(nlogn) │ O(nlogn) │
└─────────┴──────────┴──────────┴──────────┘

n = number of memory blocks
```

## Memory Block Table Format

```
╔═══════════════════════════════════════════════════════════════╗
║ Block │ Start      │ Size       │ Status      │ Process ID    ║
╠═══════╬════════════╬════════════╬═════════════╬═══════════════╣
║   1   │      0     │    200     │ ALLOCATED   │      1        ║
║   2   │    200     │    300     │ ALLOCATED   │      2        ║
║   3   │    500     │    524     │ FREE        │     -1        ║
╚═══════╩════════════╩════════════╩═════════════╩═══════════════╝

Allocations: 500 bytes (48.8%)
Free: 524 bytes (51.2%)
```

## Key Metrics Explained

### Fragmentation Index
```
Formula: ((Number_of_Free_Blocks - 1) / Number_of_Free_Blocks) × 100%

Example 1:
Free blocks: 1
Index: ((1-1)/1) × 100 = 0% ✓ (No fragmentation)

Example 2:
Free blocks: 5
Index: ((5-1)/5) × 100 = 80% ✗ (Highly fragmented)
```

### Allocation Efficiency
```
Formula: (Successful_Allocations / Total_Attempts) × 100%

Example:
Total attempts: 10
Successful: 9
Failed: 1
Efficiency: (9/10) × 100 = 90%
```

### Memory Utilization
```
Formula: (Allocated / Total) × 100%

Example:
Allocated: 500 bytes
Total: 1024 bytes
Utilization: (500/1024) × 100 = 48.8%
```

---

**Visual diagrams help understand memory management concepts!**
