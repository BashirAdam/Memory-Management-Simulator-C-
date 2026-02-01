#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <stdint.h>
#include <stdbool.h>

// Memory block structure
typedef struct MemoryBlock {
    uint32_t start;           // Start address
    uint32_t size;            // Size in bytes
    bool is_allocated;        // Whether this block is allocated
    int process_id;           // Process ID (for allocated blocks)
    struct MemoryBlock *next; // Linked list pointer
} MemoryBlock;

// Memory manager structure
typedef struct {
    uint32_t total_memory;    // Total memory size
    MemoryBlock *free_list;   // Linked list of memory blocks
    uint32_t total_allocated; // Total bytes allocated
    uint32_t allocation_count; // Number of successful allocations
    uint32_t failed_allocations; // Number of failed allocations
} MemoryManager;

// Allocation strategy enum
typedef enum {
    FIRST_FIT = 1,
    BEST_FIT = 2,
    WORST_FIT = 3
} AllocationStrategy;

// Function declarations
MemoryManager* memory_manager_init(uint32_t total_size);
void memory_manager_destroy(MemoryManager *manager);

// Allocation functions
bool allocate_memory(MemoryManager *manager, uint32_t size, int process_id, AllocationStrategy strategy);
bool deallocate_memory(MemoryManager *manager, int process_id);

// Utility functions
void compact_memory(MemoryManager *manager);
void display_memory_layout(MemoryManager *manager);
void display_statistics(MemoryManager *manager);

// Strategy-specific functions
MemoryBlock* find_first_fit(MemoryManager *manager, uint32_t size);
MemoryBlock* find_best_fit(MemoryManager *manager, uint32_t size);
MemoryBlock* find_worst_fit(MemoryManager *manager, uint32_t size);

#endif // MEMORY_MANAGER_H
