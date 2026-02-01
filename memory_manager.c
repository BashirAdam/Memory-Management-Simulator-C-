#include "memory_manager.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// Initialize memory manager with total memory size
MemoryManager* memory_manager_init(uint32_t total_size) {
    MemoryManager *manager = (MemoryManager *)malloc(sizeof(MemoryManager));
    if (manager == NULL) return NULL;

    manager->total_memory = total_size;
    manager->total_allocated = 0;
    manager->allocation_count = 0;
    manager->failed_allocations = 0;

    // Create initial free block
    manager->free_list = (MemoryBlock *)malloc(sizeof(MemoryBlock));
    if (manager->free_list == NULL) {
        free(manager);
        return NULL;
    }

    manager->free_list->start = 0;
    manager->free_list->size = total_size;
    manager->free_list->is_allocated = false;
    manager->free_list->process_id = -1;
    manager->free_list->next = NULL;

    return manager;
}

// Find block using First Fit strategy
MemoryBlock* find_first_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *current = manager->free_list;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Find block using Best Fit strategy
MemoryBlock* find_best_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *best = NULL;
    MemoryBlock *current = manager->free_list;
    uint32_t best_size = UINT32_MAX;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size && current->size < best_size) {
            best = current;
            best_size = current->size;
        }
        current = current->next;
    }
    return best;
}

// Find block using Worst Fit strategy
MemoryBlock* find_worst_fit(MemoryManager *manager, uint32_t size) {
    MemoryBlock *worst = NULL;
    MemoryBlock *current = manager->free_list;
    uint32_t worst_size = 0;
    
    while (current != NULL) {
        if (!current->is_allocated && current->size >= size && current->size > worst_size) {
            worst = current;
            worst_size = current->size;
        }
        current = current->next;
    }
    return worst;
}

// Allocate memory using specified strategy
bool allocate_memory(MemoryManager *manager, uint32_t size, int process_id, AllocationStrategy strategy) {
    if (size == 0 || size > manager->total_memory) {
        manager->failed_allocations++;
        return false;
    }

    MemoryBlock *block = NULL;

    // Select strategy
    switch (strategy) {
        case FIRST_FIT:
            block = find_first_fit(manager, size);
            break;
        case BEST_FIT:
            block = find_best_fit(manager, size);
            break;
        case WORST_FIT:
            block = find_worst_fit(manager, size);
            break;
        default:
            manager->failed_allocations++;
            return false;
    }

    if (block == NULL) {
        manager->failed_allocations++;
        return false;
    }

    // Split block if necessary
    if (block->size > size) {
        MemoryBlock *new_block = (MemoryBlock *)malloc(sizeof(MemoryBlock));
        if (new_block == NULL) {
            manager->failed_allocations++;
            return false;
        }

        new_block->start = block->start + size;
        new_block->size = block->size - size;
        new_block->is_allocated = false;
        new_block->process_id = -1;
        new_block->next = block->next;

        block->next = new_block;
    }

    // Allocate block
    block->size = size;
    block->is_allocated = true;
    block->process_id = process_id;

    manager->total_allocated += size;
    manager->allocation_count++;

    return true;
}

// Deallocate memory for a specific process
bool deallocate_memory(MemoryManager *manager, int process_id) {
    MemoryBlock *current = manager->free_list;
    bool found = false;

    // Mark all blocks belonging to process as free
    while (current != NULL) {
        if (current->is_allocated && current->process_id == process_id) {
            current->is_allocated = false;
            current->process_id = -1;
            manager->total_allocated -= current->size;
            found = true;
        }
        current = current->next;
    }

    // Coalesce adjacent free blocks
    if (found) {
        current = manager->free_list;
        while (current != NULL && current->next != NULL) {
            if (!current->is_allocated && !current->next->is_allocated) {
                current->size += current->next->size;
                MemoryBlock *temp = current->next;
                current->next = current->next->next;
                free(temp);
            } else {
                current = current->next;
            }
        }
    }

    return found;
}

// Compact memory by moving allocations (simulated)
void compact_memory(MemoryManager *manager) {
    // Collect allocated blocks
    uint32_t current_pos = 0;
    MemoryBlock *block = manager->free_list;

    // Reset all positions
    while (block != NULL) {
        if (block->is_allocated) {
            block->start = current_pos;
            current_pos += block->size;
        }
        block = block->next;
    }

    // Coalesce all free space at the end
    MemoryBlock *current = manager->free_list;
    while (current != NULL && current->next != NULL) {
        if (!current->is_allocated && !current->next->is_allocated) {
            current->size += current->next->size;
            MemoryBlock *temp = current->next;
            current->next = current->next->next;
            free(temp);
        } else {
            current = current->next;
        }
    }

    // Update free space positions
    block = manager->free_list;
    while (block != NULL) {
        if (!block->is_allocated) {
            block->start = current_pos;
        }
        block = block->next;
    }
}

// Display memory layout
void display_memory_layout(MemoryManager *manager) {
    printf("\n===== MEMORY LAYOUT =====\n");
    printf("Total Memory: %u bytes\n", manager->total_memory);
    printf("Allocated: %u bytes (%.1f%%)\n", 
           manager->total_allocated, 
           (manager->total_allocated * 100.0) / manager->total_memory);
    printf("Free: %u bytes (%.1f%%)\n\n", 
           manager->total_memory - manager->total_allocated,
           ((manager->total_memory - manager->total_allocated) * 100.0) / manager->total_memory);

    printf("Block Layout:\n");
    printf("%-8s %-12s %-12s %-15s %-12s\n", "Block", "Start", "Size", "Status", "Process ID");
    printf("---------------------------------------------------------\n");

    MemoryBlock *current = manager->free_list;
    int block_num = 1;

    while (current != NULL) {
        const char *status = current->is_allocated ? "ALLOCATED" : "FREE";
        int pid = current->is_allocated ? current->process_id : -1;

        printf("%-8d %-12u %-12u %-15s %-12d\n", 
               block_num++, current->start, current->size, status, pid);

        current = current->next;
    }
    printf("---------------------------------------------------------\n");
}

// Display fragmentation statistics
void display_statistics(MemoryManager *manager) {
    printf("\n===== MEMORY STATISTICS =====\n");
    printf("Total Allocations: %u\n", manager->allocation_count);
    printf("Failed Allocations: %u\n", manager->failed_allocations);
    printf("Total Allocated: %u bytes\n", manager->total_allocated);
    printf("Total Free: %u bytes\n", manager->total_memory - manager->total_allocated);

    // Calculate fragmentation
    MemoryBlock *current = manager->free_list;
    int free_block_count = 0;
    uint32_t max_free_block = 0;

    while (current != NULL) {
        if (!current->is_allocated) {
            free_block_count++;
            if (current->size > max_free_block) {
                max_free_block = current->size;
            }
        }
        current = current->next;
    }

    printf("\nFragmentation Analysis:\n");
    printf("Number of Free Blocks: %d\n", free_block_count);
    printf("Largest Free Block: %u bytes\n", max_free_block);

    if (manager->total_memory - manager->total_allocated > 0) {
        double fragmentation = 1.0 - ((double)max_free_block / (manager->total_memory - manager->total_allocated));
        printf("Internal Fragmentation: %.2f%%\n", fragmentation * 100);
    }

    // Allocation efficiency
    if (manager->allocation_count > 0) {
        double efficiency = (manager->allocation_count - manager->failed_allocations) * 100.0 / manager->allocation_count;
        printf("Allocation Efficiency: %.2f%%\n", efficiency);
    }

    printf("============================\n\n");
}

// Destroy memory manager
void memory_manager_destroy(MemoryManager *manager) {
    if (manager == NULL) return;

    MemoryBlock *current = manager->free_list;
    while (current != NULL) {
        MemoryBlock *temp = current;
        current = current->next;
        free(temp);
    }
    free(manager);
}
