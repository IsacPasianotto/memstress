#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <omp.h>

#include "allocate_and_do_nothing.h"

#include <unistd.h>

#include "log_to_file.h"
#include "utils.h"

void allocate_and_do_nothing(size_t size, unsigned int seconds)
{
    char* buffer = (char*)malloc(size);
    if (buffer == NULL)
    {
        fprintf(stderr, "ERROR: memory allocation failed - func: allocade_and_do_nothing.c/allocate_and_do_nothing\n");
        exit(ERR_MEMORY_ALLOCATION_FAILED);
    }
    write_event_to_file("[start] allocate_and_do_nothing.c", EVENT_FILENAME);
#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();
        uint64_t chunk = size / nthreads;
        uint64_t start = tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size % chunk : chunk;
        // write a simple pattern
        memset(buffer + start, 0x0A, len);
    }
    sleep(seconds);
    write_event_to_file("[end] allocate_and_do_nothing.c", EVENT_FILENAME);
    free(buffer);
}