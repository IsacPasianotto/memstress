#include <stdio.h>
#include <unistd.h>

#include "allocate_and_do_nothing.h"
#include "bw_evaluation.h"
#include "cli_interface.h"
#include "count_mem_bytes.h"
#include "hold_memory_bitflip.h"
#include "hold_memory_constant_pattern.h"
#include "hold_memory_random_pattern.h"
#include "allocate_and_do_nothing.h"
#include "log_to_file.h"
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

    // in debug mode do not run the whole benchmark!
#ifdef DEBUG
    printf("Running `hold_memory_constant_pattern` func for %ud seconds",opts.time_to_run);
    double bw1 = hold_memory_constant_pattern(bytes_to_allocate, opts.time_to_run);
    printf("Running `hold_memory_bitflip` func for %ud seconds",opts.time_to_run);
    double bw2 = hold_memory_bitflip(bytes_to_allocate, opts.time_to_run);
    printf("Running `hold_memory_random_pattern` func for %ud seconds",opts.time_to_run);
    double bw3 = hold_memory_random_pattern(bytes_to_allocate, opts.time_to_run);
    printf(CYAN "[ debug - main ]" RESET_COL "func \t\t\t bw\n");
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_constant_pattern\t%.3f MB/s\n", bw1);
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_bitflip\t\t%.3f MB/s\n", bw2);
    printf(CYAN "[ debug - main ]" RESET_COL " hold_memory_random_pattern\t%.3f MB/s\n", bw3);
    //return EXIT_SUCCESS;
#endif

    // 3. otherwise launch the various stress test

    write_csv_header(CSV_FILENAME);
    // 3.1 allocate_and_to_nothing
    for (int i = 0; i < opts.number_of_runs; i++)
    {
        char string[256];
        snprintf(string, sizeof(string), "[start] allocate_and_do_nothing iteration %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        allocate_and_do_nothing(bytes_to_allocate, opts.time_to_run);
        sleep(opts.seconds_across_runs);
        snprintf(string, sizeof(string), "[end] allocate_and_do_nothing iteration %d", i);
        write_event_to_file(string, EVENT_FILENAME);
    }
    // 3.2 hold_memory_constant_pattern
    for (int i = 0; i < opts.number_of_runs; i++)
    {
        char string[256];
        snprintf(string, sizeof(string), "[start] hold_memory_constant_pattern %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        double bw = hold_memory_constant_pattern(bytes_to_allocate, opts.time_to_run);
        sleep(opts.seconds_across_runs);
        snprintf(string, sizeof(string), "[end] hold_memory_constant_pattern %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        write_bw_record(CSV_FILENAME, "hold_memory_constant_pattern", bw);
    }
    // 3.3 hold_memory_bitflip
    for (int i = 0; i < opts.number_of_runs; i++)
    {
        char string[256];
        snprintf(string, sizeof(string), "[start] hold_memory_bitflip %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        double bw = hold_memory_bitflip(bytes_to_allocate, opts.time_to_run);
        sleep(opts.seconds_across_runs);
        snprintf(string, sizeof(string), "[end] hold_memory_bitflip %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        write_bw_record(CSV_FILENAME, "hold_memory_bitflip", bw);
    }
    // 3.4 holt_memory_random_pattern
    for (int i = 0; i < opts.number_of_runs; i++)
    {
        char string[256];
        snprintf(string, sizeof(string), "[start] hold_memory_random_pattern %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        double bw = hold_memory_random_pattern(bytes_to_allocate, opts.time_to_run);
        sleep(opts.seconds_across_runs);
        snprintf(string, sizeof(string), "[end] hold_memory_random_pattern %d", i);
        write_event_to_file(string, EVENT_FILENAME);
        write_bw_record(CSV_FILENAME, "hold_memory_random_pattern", bw);
    }

    return EXIT_SUCCESS;
}