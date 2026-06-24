#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>

#include "hold_memory_bitflip.h"

#include "log_to_file.h"
#include "utils.h"

static char *touch_memory_first(size_t size)
{
    char *buffer = (char *) malloc(size);
    if (buffer == NULL)
    {
        fprintf(stderr, "ERROR: memory allocation failed - func: hold_memory_constant_pattern.c/touch_memory_first\n");
        exit(ERR_MEMORY_ALLOCATION_FAILED);
    }
#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();
        uint64_t chunk = size / nthreads;
        uint64_t start = (uint64_t) tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size - start : chunk;

        uint64_t *tptr = (uint64_t *) (buffer + start);
        uint64_t pattern = CONST_BITFLIP_PATTERN2;
        uint64_t num_words = len / sizeof(uint64_t);
        for (uint64_t i = 0; i < num_words; i++)
        {
            tptr[i] = pattern;
        }
    }
    return buffer;
}

double hold_memory_bitflip(size_t size, unsigned int seconds)
{
    char *buffer = (char *) touch_memory_first(size);
    unsigned int iterperformed = 0;
    double bw = 0.0;

    write_event_to_file("[start] hold_memory_bitflip", EVENT_FILENAME);

#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();
        uint64_t chunk = size / nthreads;
        uint64_t start = (uint64_t) tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size - start : chunk;
        uint64_t *tptr = (uint64_t *) (buffer + start);
        // uint64_t pattern1 = CONST_BITFLIP_PATTERN1;
        // uint64_t pattern2 = CONST_BITFLIP_PATTERN2;
        uint64_t num_words = len / sizeof(uint64_t);
        unsigned int localiter = 0;

        double starttime, elapsed_time;
        starttime = omp_get_wtime();
        elapsed_time = 0.0;

        while (elapsed_time < seconds)
        {
            uint64_t pattern = localiter % 2 == 0 ? CONST_BITFLIP_PATTERN1 : CONST_BITFLIP_PATTERN2;
            // for (uint64_t i = 0; i < num_words; i++)
            // {
            //     tptr[i] = pattern1;
            // }
            // for (uint64_t i = 0; i < num_words; i++)
            // {
            //     tptr[i] = pattern2;
            // }
            for (uint64_t i = 0; i < num_words; i++)
            {
                tptr[i] = pattern;
            }
            localiter++;

            #pragma omp single nowait
            iterperformed++;

            elapsed_time = omp_get_wtime() - starttime;
        }
    }
    write_event_to_file("[end] hold_memory_bitflip", EVENT_FILENAME);

    // double time read-write in this loop 2.0 -> 4.0
    bw = 2.0 * size * iterperformed / seconds;
    bw = bw / (1024.0 * 1024.0);
    free(buffer);
    return bw;
}
