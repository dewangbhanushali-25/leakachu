
#include "memscope.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    printf("MemScope demonstration started\n");

    /* Allocation 1 */
    char *buffer = ms_malloc(128);

    if (buffer == NULL) {
        perror("ms_malloc");
        return 1;
    }

    strcpy(buffer, "Embedded systems memory profiling");

    printf("Buffer: %s\n", buffer);

    /* Allocation 2 */
    int *sensor_data = ms_calloc(10, sizeof(int));

    if (sensor_data == NULL) {
        ms_free(buffer);
        perror("ms_calloc");
        return 1;
    }

    for (int i = 0; i < 10; i++) {
        sensor_data[i] = i * 10;
    }

    /* Resize allocation */
    sensor_data = ms_realloc(sensor_data, 20 * sizeof(int));

    if (sensor_data == NULL) {
        ms_free(buffer);
        perror("ms_realloc");
        return 1;
    }

    /* Intentionally free only one allocation */
    ms_free(buffer);

    /* Generate report */
    ms_report();

    ms_free(sensor_data);

    /* Final report and cleanup */
    ms_shutdown();

    return 0;
}
