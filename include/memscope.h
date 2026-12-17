#ifndef MEMSCOPE_h

#define MEMSCOPE_h

#include <stddef.h>
#include<stdint.h>

typedef struct{
    size_t active_allocations;
    size_t total_allocations;
    size_t total_frees;
    size_t current_bytes;
     size_t peak_bytes;
    size_t total_bytes_allocated;
} ms_stats_t;
void *ms_malloc(size_t size);
void *ms_calloc(size_t count, size_t size);
void *ms_realloc(void *ptr, size_t size);
void ms_free(void *ptr);

ms_stats_t ms_get_stats(void);
void ms_report(void);
void ms_shutdown(void);

#endif