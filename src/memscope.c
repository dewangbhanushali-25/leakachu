
#include "memscope.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <errno.h>
#include <limits.h>

/* Allocation metadata */

typedef struct allocation {
    void *address;
    size_t size;
    int active;
    struct allocation *next;
} allocation_t;

/* Global tracking state */

static allocation_t *allocation_head = NULL;

static ms_stats_t stats = {0};

/* Find active or previously freed allocation */

static allocation_t *find_allocation(void *ptr)
{
    allocation_t *current = allocation_head;

    while (current != NULL) {
        if (current->address == ptr) {
            return current;
        }

        current = current->next;
    }

    return NULL;
}

/* Create metadata for a new allocation */

static int track_allocation(void *ptr, size_t size)
{
    allocation_t *node = malloc(sizeof(allocation_t));

    if (node == NULL) {
        return -1;
    }

    node->address = ptr;
    node->size = size;
    node->active = 1;

    node->next = allocation_head;
    allocation_head = node;

    stats.active_allocations++;
    stats.total_allocations++;
    stats.current_bytes += size;
    stats.total_bytes_allocated += size;

    if (stats.current_bytes > stats.peak_bytes) {
        stats.peak_bytes = stats.current_bytes;
    }

    return 0;
}

/* Allocate memory */

void *ms_malloc(size_t size)
{
    if (size == 0) {
        errno = EINVAL;
        return NULL;
    }

    void *ptr = malloc(size);

    if (ptr == NULL) {
        return NULL;
    }

    if (track_allocation(ptr, size) != 0) {
        free(ptr);
        return NULL;
    }

    return ptr;
}

/* Allocate zero-initialized memory */

void *ms_calloc(size_t count, size_t size)
{
    if (size != 0 && count > SIZE_MAX / size) {
        errno = ENOMEM;
        return NULL;
    }

    size_t total = count * size;

    if (total == 0) {
        errno = EINVAL;
        return NULL;
    }

    void *ptr = calloc(count, size);

    if (ptr == NULL) {
        return NULL;
    }

    if (track_allocation(ptr, total) != 0) {
        free(ptr);
        return NULL;
    }

    return ptr;
}

/* Free tracked memory */

void ms_free(void *ptr)
{
    if (ptr == NULL) {
        return;
    }

    allocation_t *node = find_allocation(ptr);

    if (node == NULL || !node->active) {
        fprintf(stderr,
                "[MemScope] Invalid or double free: %p\n",
                ptr);
        return;
    }

    free(ptr);

    stats.current_bytes -= node->size;
    stats.active_allocations--;
    stats.total_frees++;

    node->active = 0;
    node->size = 0;
}

/* Resize tracked memory */

void *ms_realloc(void *ptr, size_t size)
{
    if (ptr == NULL) {
        return ms_malloc(size);
    }

    if (size == 0) {
        ms_free(ptr);
        return NULL;
    }

    allocation_t *node = find_allocation(ptr);

    if (node == NULL || !node->active) {
        errno = EINVAL;
        return NULL;
    }

    size_t old_size = node->size;

    void *new_ptr = realloc(ptr, size);

    if (new_ptr == NULL) {
        return NULL;
    }

    stats.current_bytes -= old_size;
    stats.current_bytes += size;

    stats.total_bytes_allocated += size;

    node->address = new_ptr;
    node->size = size;

    if (stats.current_bytes > stats.peak_bytes) {
        stats.peak_bytes = stats.current_bytes;
    }

    return new_ptr;
}

/* Return current statistics */

ms_stats_t ms_get_stats(void)
{
    return stats;
}

/* Generate memory report */

void ms_report(void)
{
    printf("\n========== MemScope Report ==========\n");

    printf("Active allocations : %zu\n",
           stats.active_allocations);

    printf("Total allocations  : %zu\n",
           stats.total_allocations);

    printf("Total frees        : %zu\n",
           stats.total_frees);

    printf("Current memory     : %zu bytes\n",
           stats.current_bytes);

    printf("Peak memory        : %zu bytes\n",
           stats.peak_bytes);

    printf("Total allocated    : %zu bytes\n",
           stats.total_bytes_allocated);

    printf("\n---------- Memory Leaks ----------\n");

    allocation_t *current = allocation_head;

    while (current != NULL) {

        if (current->active) {
            printf("LEAK: Address=%p | Size=%zu bytes\n",
                   current->address,
                   current->size);
        }

        current = current->next;
    }

    printf("=====================================\n");
}

/* Release tracking metadata */

void ms_shutdown(void)
{
    ms_report();

    allocation_t *current = allocation_head;

    while (current != NULL) {
        allocation_t *next = current->next;

        /*
         * Do not free active user allocations here.
         * Report them so the application can fix its leaks.
         */

        free(current);
        current = next;
    }

    allocation_head = NULL;
}
