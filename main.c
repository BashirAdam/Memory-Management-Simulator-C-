#include "memory_manager.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Helper function to print menu
void print_menu() {
    printf("\n===== MEMORY MANAGEMENT SIMULATOR =====\n");
    printf("1. Allocate Memory (First Fit)\n");
    printf("2. Allocate Memory (Best Fit)\n");
    printf("3. Allocate Memory (Worst Fit)\n");
    printf("4. Deallocate Memory\n");
    printf("5. Compact Memory\n");
    printf("6. Display Memory Layout\n");
    printf("7. Display Statistics\n");
    printf("8. Run Demo\n");
    printf("9. Exit\n");
    printf("=========================================\n");
    printf("Enter your choice: ");
}

// Demonstration with predefined scenarios
void run_demo(MemoryManager *unused_manager) {
    (void)unused_manager; // Suppress unused parameter warning
    printf("\n===== RUNNING DEMONSTRATION =====\n\n");

    printf("Demo: Comparing Allocation Strategies\n");
    printf("Total Memory: 1024 bytes\n\n");

    // Scenario 1: First Fit
    printf("--- FIRST FIT ALLOCATION ---\n");
    MemoryManager *ff_manager = memory_manager_init(1024);

    allocate_memory(ff_manager, 200, 1, FIRST_FIT);
    printf("Allocated 200 bytes for Process 1\n");

    allocate_memory(ff_manager, 300, 2, FIRST_FIT);
    printf("Allocated 300 bytes for Process 2\n");

    allocate_memory(ff_manager, 150, 3, FIRST_FIT);
    printf("Allocated 150 bytes for Process 3\n");

    display_memory_layout(ff_manager);
    display_statistics(ff_manager);

    deallocate_memory(ff_manager, 2);
    printf("Deallocated Process 2\n");
    display_memory_layout(ff_manager);

    allocate_memory(ff_manager, 250, 4, FIRST_FIT);
    printf("Allocated 250 bytes for Process 4 (First Fit)\n");
    display_memory_layout(ff_manager);
    display_statistics(ff_manager);

    memory_manager_destroy(ff_manager);

    // Scenario 2: Best Fit
    printf("\n--- BEST FIT ALLOCATION ---\n");
    MemoryManager *bf_manager = memory_manager_init(1024);

    allocate_memory(bf_manager, 200, 1, BEST_FIT);
    printf("Allocated 200 bytes for Process 1\n");

    allocate_memory(bf_manager, 300, 2, BEST_FIT);
    printf("Allocated 300 bytes for Process 2\n");

    allocate_memory(bf_manager, 150, 3, BEST_FIT);
    printf("Allocated 150 bytes for Process 3\n");

    display_memory_layout(bf_manager);
    display_statistics(bf_manager);

    deallocate_memory(bf_manager, 2);
    printf("Deallocated Process 2\n");
    display_memory_layout(bf_manager);

    allocate_memory(bf_manager, 250, 4, BEST_FIT);
    printf("Allocated 250 bytes for Process 4 (Best Fit)\n");
    display_memory_layout(bf_manager);
    display_statistics(bf_manager);

    memory_manager_destroy(bf_manager);

    // Scenario 3: Worst Fit
    printf("\n--- WORST FIT ALLOCATION ---\n");
    MemoryManager *wf_manager = memory_manager_init(1024);

    allocate_memory(wf_manager, 200, 1, WORST_FIT);
    printf("Allocated 200 bytes for Process 1\n");

    allocate_memory(wf_manager, 300, 2, WORST_FIT);
    printf("Allocated 300 bytes for Process 2\n");

    allocate_memory(wf_manager, 150, 3, WORST_FIT);
    printf("Allocated 150 bytes for Process 3\n");

    display_memory_layout(wf_manager);
    display_statistics(wf_manager);

    deallocate_memory(wf_manager, 2);
    printf("Deallocated Process 2\n");
    display_memory_layout(wf_manager);

    allocate_memory(wf_manager, 250, 4, WORST_FIT);
    printf("Allocated 250 bytes for Process 4 (Worst Fit)\n");
    display_memory_layout(wf_manager);
    display_statistics(wf_manager);

    memory_manager_destroy(wf_manager);

    printf("\n===== DEMONSTRATION COMPLETE =====\n");
}

int main() {
    uint32_t total_memory = 1024; // 1024 bytes
    MemoryManager *manager = memory_manager_init(total_memory);

    if (manager == NULL) {
        printf("Failed to initialize memory manager\n");
        return 1;
    }

    printf("Memory Management Simulator initialized\n");
    printf("Total Memory: %u bytes\n\n", total_memory);

    int choice;
    uint32_t size;
    int process_id;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter size to allocate (bytes): ");
                scanf("%u", &size);
                printf("Enter process ID: ");
                scanf("%d", &process_id);

                if (allocate_memory(manager, size, process_id, FIRST_FIT)) {
                    printf("Successfully allocated %u bytes for Process %d\n", size, process_id);
                } else {
                    printf("Failed to allocate %u bytes\n", size);
                }
                display_memory_layout(manager);
                break;

            case 2:
                printf("Enter size to allocate (bytes): ");
                scanf("%u", &size);
                printf("Enter process ID: ");
                scanf("%d", &process_id);

                if (allocate_memory(manager, size, process_id, BEST_FIT)) {
                    printf("Successfully allocated %u bytes for Process %d\n", size, process_id);
                } else {
                    printf("Failed to allocate %u bytes\n", size);
                }
                display_memory_layout(manager);
                break;

            case 3:
                printf("Enter size to allocate (bytes): ");
                scanf("%u", &size);
                printf("Enter process ID: ");
                scanf("%d", &process_id);

                if (allocate_memory(manager, size, process_id, WORST_FIT)) {
                    printf("Successfully allocated %u bytes for Process %d\n", size, process_id);
                } else {
                    printf("Failed to allocate %u bytes\n", size);
                }
                display_memory_layout(manager);
                break;

            case 4:
                printf("Enter process ID to deallocate: ");
                scanf("%d", &process_id);

                if (deallocate_memory(manager, process_id)) {
                    printf("Successfully deallocated memory for Process %d\n", process_id);
                } else {
                    printf("Process %d not found\n", process_id);
                }
                display_memory_layout(manager);
                break;

            case 5:
                printf("Compacting memory...\n");
                compact_memory(manager);
                printf("Memory compaction complete\n");
                display_memory_layout(manager);
                break;

            case 6:
                display_memory_layout(manager);
                break;

            case 7:
                display_statistics(manager);
                break;

            case 8:
                run_demo(manager);
                break;

            case 9:
                printf("Exiting Memory Management Simulator\n");
                memory_manager_destroy(manager);
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
