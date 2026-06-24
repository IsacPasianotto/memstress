#include <stdio.h>

#include "bw_evaluation.h"
#include "cli_interface.h"
#include "count_mem_bytes.h"
#include "hold_memory_bitflip.h"
#include "hold_memory_constant_pattern.h"
#include "hold_memory_random_pattern.h"
#include "utils.h"

int main(int argc, char *argv[])
{
    // 1. parse the outputs
    options_t opts;
    parse_arguments(argc, argv, &opts);

    uint64_t bytes_to_allocate = opts.size_to_alloc ? get_bytes_count_from_string(opts.size_to_alloc) : get_ram_bytes_to_allocate(opts.percentage_to_fill);

    //2. if -e then estimate the bw and exit
    if (opts.make_bw_estimate)
    {
        double bw = estimate_bw(bytes_to_allocate);
        printf("Estimated bandwidth: %.2f GB/s\n", bw);
        return EXIT_SUCCESS;
    }

    // 3. otherwise launch the various stress test
    printf("Running `hold_memory_constant_pattern` func for %ud seconds",opts.time_to_run);
    double bw1 = hold_memory_constant_pattern(bytes_to_allocate, opts.time_to_run);
    printf("Running `hold_memory_bitflip` func for %ud seconds",opts.time_to_run);
    double bw2 = hold_memory_bitflip(bytes_to_allocate, opts.time_to_run);
    printf("Running `hold_memory_random_pattern` func for %ud seconds",opts.time_to_run);
    double bw3 = hold_memory_random_pattern(bytes_to_allocate, opts.time_to_run);
#ifdef DEBUG
    printf(CYAN "[ debug - main ]" RESET_COL "func \t\t\t bw\n");
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_constant_pattern\t%.3f MB/s\n", bw1);
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_bitflip\t\t%.3f MB/s\n", bw2);
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_random_pattern\t%.3f MB/s\n", bw3);
#endif


    printf("For now nothing is implemented yet!\n");
    return EXIT_SUCCESS;
}
