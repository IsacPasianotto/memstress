#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <omp.h>
#include "bw_evaluation.h"

#include "utils.h"

// avoid fist-touch faults during timed section
static char* touch_memory_first(size_t size)
{
    char* buffer;
    buffer = (char *) malloc(size);
    if (buffer == NULL)
    {
        fprintf(stderr, "ERROR: memory allocation failed - func: bw_evaluation.c/touch_memory_fist\n");
        exit(ERR_MEMORY_ALLOCATION_FAILED);
    }
#pragma omp parallel
    {
        int nthreads = omp_get_num_threads();
        int tid = omp_get_thread_num();
        uint64_t chunk = size / nthreads;
        uint64_t start = tid * chunk;
        uint64_t len = (tid == nthreads - 1) ? size % chunk : chunk;
        memset(buffer + start, 0, len);
    }
    return buffer;
}

double estimate_bw(uint64_t size_to_alloc)
{
    double start_time, end_time, elapsed_time;
    double bw;

    bw = 0;

    for (int iter = 0; iter < ITER_BW_ESTIMATION; iter++)
    {
        char* buffer = touch_memory_first(size_to_alloc);
        start_time = omp_get_wtime();
#pragma omp parallel
        {
            int nthreads = omp_get_num_threads();
            int tid = omp_get_thread_num();
            uint64_t chunk = size_to_alloc / nthreads;
            uint64_t start = tid * chunk;
            uint64_t len = (tid == nthreads - 1) ? size_to_alloc % chunk : chunk;
            // write a simple pattern
            memset(buffer + start, 0x0A, len);
        }
        end_time = omp_get_wtime();
        elapsed_time = end_time - start_time;
        /*
         * A store to a line not already exclusively cached triggers an
         * implicit Read-For-Ownership before the write-back, so real bus
         * traffic is ~2x the "intended" write size (1x RFO read + 1x write).
         * Benchmark like STREAM counts all bytes moved (reads+writes), so
         * we do the same to get a comparable number.
         */
        double bytes_moved = (double) size_to_alloc * 2.0;
        bw += bytes_moved / elapsed_time;
        free(buffer);
    }
    bw = bw / ITER_BW_ESTIMATION;
    // return in MB/s
    bw = bw / (1024.0 * 1024.0);
    return bw;
}