#include "memory_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

// Test initialization
void test_init() {
    printf("Testing: Initialization...\n");
    MemoryManager *manager = memory_manager_init(1024);
    assert(manager != NULL);
    assert(manager->total_memory == 1024);
    assert(manager->total_allocated == 0);
    assert(manager->allocation_count == 0);
    assert(manager->free_list != NULL);
    memory_manager_destroy(manager);
    printf("✓ Initialization test passed\n\n");
}

// Test First Fit allocation
void test_first_fit() {
    printf("Testing: First Fit Allocation...\n");
    MemoryManager *manager = memory_manager_init(1024);

    bool result = allocate_memory(manager, 200, 1, FIRST_FIT);
    assert(result == true);
    assert(manager->total_allocated == 200);

    result = allocate_memory(manager, 300, 2, FIRST_FIT);
    assert(result == true);
    assert(manager->total_allocated == 500);

    // Should find the first fit (the gap or beginning)
    result = allocate_memory(manager, 400, 3, FIRST_FIT);
    assert(result == true);
    assert(manager->total_allocated == 900);

    memory_manager_destroy(manager);
    printf("✓ First Fit test passed\n\n");
}

// Test Best Fit allocation
void test_best_fit() {
    printf("Testing: Best Fit Allocation...\n");
    MemoryManager *manager = memory_manager_init(1024);

    allocate_memory(manager, 200, 1, BEST_FIT);
    allocate_memory(manager, 200, 2, BEST_FIT);
    allocate_memory(manager, 200, 3, BEST_FIT);

    // Deallocate middle block
    deallocate_memory(manager, 2);
    assert(manager->total_allocated == 400);

    // Best fit should use the 200-byte gap
    bool result = allocate_memory(manager, 100, 4, BEST_FIT);
    assert(result == true);

    memory_manager_destroy(manager);
    printf("✓ Best Fit test passed\n\n");
}

// Test Worst Fit allocation
void test_worst_fit() {
    printf("Testing: Worst Fit Allocation...\n");
    MemoryManager *manager = memory_manager_init(1024);

    allocate_memory(manager, 100, 1, WORST_FIT);
    allocate_memory(manager, 150, 2, WORST_FIT);
    allocate_memory(manager, 100, 3, WORST_FIT);

    // Deallocate first block (100 bytes)
    deallocate_memory(manager, 1);
    // Deallocate second block (150 bytes)
    deallocate_memory(manager, 2);

    // Worst fit should prefer the larger gap (150 bytes coalesced)
    bool result = allocate_memory(manager, 100, 4, WORST_FIT);
    assert(result == true);

    memory_manager_destroy(manager);
    printf("✓ Worst Fit test passed\n\n");
}

// Test deallocation
void test_deallocation() {
    printf("Testing: Deallocation...\n");
    MemoryManager *manager = memory_manager_init(1024);

    allocate_memory(manager, 200, 1, FIRST_FIT);
    allocate_memory(manager, 300, 2, FIRST_FIT);
    assert(manager->total_allocated == 500);

    bool result = deallocate_memory(manager, 1);
    assert(result == true);
    assert(manager->total_allocated == 300);

    result = deallocate_memory(manager, 2);
    assert(result == true);
    assert(manager->total_allocated == 0);

    memory_manager_destroy(manager);
    printf("✓ Deallocation test passed\n\n");
}

// Test coalescing
void test_coalescing() {
    printf("Testing: Memory Coalescing...\n");
    MemoryManager *manager = memory_manager_init(1024);

    allocate_memory(manager, 100, 1, FIRST_FIT);
    allocate_memory(manager, 100, 2, FIRST_FIT);
    allocate_memory(manager, 100, 3, FIRST_FIT);

    // Deallocate adjacent blocks
    deallocate_memory(manager, 1);
    deallocate_memory(manager, 2);

    // Count free blocks - should be coalesced
    int free_blocks = 0;
    MemoryBlock *current = manager->free_list;
    while (current != NULL) {
        if (!current->is_allocated) {
            free_blocks++;
        }
        current = current->next;
    }

    // Should have 2 free blocks (coalesced) + 1 allocated block
    assert(free_blocks == 2);

    memory_manager_destroy(manager);
    printf("✓ Coalescing test passed\n\n");
}

// Test memory limits
void test_memory_limits() {
    printf("Testing: Memory Limits...\n");
    MemoryManager *manager = memory_manager_init(1024);

    // Try to allocate more than total
    bool result = allocate_memory(manager, 2000, 1, FIRST_FIT);
    assert(result == false);

    // Allocate entire memory
    result = allocate_memory(manager, 1024, 1, FIRST_FIT);
    assert(result == true);

    // Try to allocate on full memory
    result = allocate_memory(manager, 1, 2, FIRST_FIT);
    assert(result == false);

    memory_manager_destroy(manager);
    printf("✓ Memory limits test passed\n\n");
}

// Test fragmentation
void test_fragmentation() {
    printf("Testing: Fragmentation Analysis...\n");
    MemoryManager *manager = memory_manager_init(1024);

    // Create fragmented memory
    allocate_memory(manager, 100, 1, FIRST_FIT);
    allocate_memory(manager, 100, 2, FIRST_FIT);
    allocate_memory(manager, 100, 3, FIRST_FIT);

    deallocate_memory(manager, 1);
    deallocate_memory(manager, 3);

    // Memory is now fragmented: [FREE 100][ALLOCATED 100][FREE 100][FREE 724]
    display_statistics(manager);

    memory_manager_destroy(manager);
    printf("✓ Fragmentation test passed\n\n");
}

// Test compaction
void test_compaction() {
    printf("Testing: Memory Compaction...\n");
    MemoryManager *manager = memory_manager_init(1024);

    allocate_memory(manager, 100, 1, FIRST_FIT);
    allocate_memory(manager, 100, 2, FIRST_FIT);
    allocate_memory(manager, 100, 3, FIRST_FIT);

    deallocate_memory(manager, 2);

    compact_memory(manager);

    // After compaction, all allocated memory should be contiguous
    // and all free space at the end
    printf("Memory after compaction:\n");
    display_memory_layout(manager);

    memory_manager_destroy(manager);
    printf("✓ Compaction test passed\n\n");
}

void run_all_tests() {
    printf("===== RUNNING UNIT TESTS =====\n\n");
    
    test_init();
    test_first_fit();
    test_best_fit();
    test_worst_fit();
    test_deallocation();
    test_coalescing();
    test_memory_limits();
    test_fragmentation();
    test_compaction();

    printf("===== ALL TESTS PASSED =====\n");
}

int main() {
    run_all_tests();
    return 0;
}
