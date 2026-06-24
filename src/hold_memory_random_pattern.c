#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <omp.h>

#include "hold_memory_random_pattern.h"
#include "log_to_file.h"
#include "utils.h"

static char* touch_memory_first(size_t size)
{
    char* buffer = (char*)malloc(size);
    if (buffer == NULL)
    {
        fprintf(stderr, "ERROR: memory allocation failed - func: hold_memory_random_pattern.c/touch_memory_first\n");
        exit(ERR_MEMORY_ALLOCATION_FAILED);
    }
#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();
        uint64_t chunk = size / nthreads;
        uint64_t start = (uint64_t)tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size - start : chunk;

        uint64_t* tptr = (uint64_t*)(buffer + start);

        // allocate something which is not all 0 or all 1
        uint64_t pattern =  0xdeadbeefcafebabeULL ^((uint64_t)tid * 0x9e3779b97f4a7c15ULL);
        uint64_t num_words = len / sizeof(uint64_t);
        for (uint64_t i = 0; i < num_words; i++)
        {
            tptr[i] = pattern;
        }
    }
    return buffer;
}

double hold_memory_random_pattern(size_t size, unsigned int seconds)
{
    char* buffer = touch_memory_first(size);
    unsigned int iterperformed = 0;
    double bw = 0.0;
    write_event_to_file("[start] hold_memory_random_pattern", EVENT_FILENAME);

#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();

        uint64_t chunk = size / nthreads;
        uint64_t start = (uint64_t)tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size - start : chunk;
        uint64_t* tptr = (uint64_t*)(buffer + start);
        uint_fast64_t pattern = tid + 1;
        uint64_t num_words = len / sizeof(uint64_t);

        double starttime, elapsedtime;
        starttime = omp_get_wtime();
        elapsedtime = 0.0;

        while (elapsedtime < seconds)
        {
            for (uint64_t i = 0; i < num_words; i++)
            {
                // XorShift PRNG
                pattern ^= pattern << 13;
                pattern ^= pattern >> 7;
                pattern ^= pattern << 17;

                tptr[i] = pattern;
            }
            #pragma omp single nowait
            iterperformed++;

            elapsedtime = omp_get_wtime() - starttime;
        }
    }
    write_event_to_file("[end] hold_memory_random_pattern", EVENT_FILENAME);
    bw = 2.0 * size * iterperformed / seconds;
    bw = bw / (1024.0 * 1024.0);
    free(buffer);
    return bw;
}