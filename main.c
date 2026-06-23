#include <stdio.h>
#include <stdlib.h>

#include "utils.h"
#include "cli_interface.h"
#include "count_mem_bytes.h"

int main(int argc, char *argv[])
{
    // 1. parse the outputs
    options_t opts;
    parse_arguments(argc, argv, &opts);

    uint64_t bytes_to_allocate = opts.size_to_alloc ? get_bytes_count_from_string(opts.size_to_alloc) : get_ram_bytes_to_allocate(opts.percentage_to_fill);

    printf("For now nothing is implemented yet!");

    return EXIT_SUCCESS;
}
