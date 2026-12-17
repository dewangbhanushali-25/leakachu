
#include "memscope.h"

#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    printf("Running MemScope tests...\n");

    /* Test 1: malloc */
    char *ptr = ms_malloc(100);
    assert(ptr != NULL);

    ms_stats_t stats = ms_get_stats();

    assert(stats.active_allocations == 1);
    assert(stats.current_bytes == 100);

    /* Test 2: calloc */
    int *values = ms_calloc(10, sizeof(int));
    assert(values != NULL);

    for (int i = 0; i < 10; i++) {
        assert(values[i] == 0);
    }

    /* Test 3: realloc */
    values = ms_realloc(values, 20 * sizeof(int));
    assert(values != NULL);

    stats = ms_get_stats();

    assert(stats.current_bytes == 180);
    assert(stats.active_allocations == 2);

    /* Test 4: free */
    ms_free(ptr);
    ms_free(values);

    stats = ms_get_stats();

    assert(stats.active_allocations == 0);
    assert(stats.current_bytes == 0);

    /* Test 5: invalid size */
    assert(ms_malloc(0) == NULL);

    printf("All basic tests passed!\n");

    ms_shutdown();

    return 0;
}
