#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <stdint.h>

#include "utils.h"
#include "count_mem_bytes.h"

uint64_t get_total_ram_bytes()
{
    long pages = sysconf(_SC_PHYS_PAGES);
    long page_size = sysconf(_SC_PAGE_SIZE);

    if (pages == -1 || page_size == -1)
    {
        perror("sysconf");
        exit(ERR_SYSCONF_FAILED);
    }
    uint64_t total_bytes = (uint64_t)pages * (uint64_t)page_size;

#ifdef DEBUG
    printf(GREEN "[ debug - get_total_ram_bytes ]" RESET_COL " Total RAM: %llu bytes [~ %llu GB]\n", total_bytes,
           total_bytes / (1024 * 1024 * 1024));
#endif
    return total_bytes;
}


uint64_t get_ram_bytes_to_allocate(double percentage)
{
    uint64_t available_ram = get_total_ram_bytes();
    uint64_t bytes_to_allocate = (available_ram * percentage) / 100;

#ifdef DEBUG
    printf(GREEN "[ debug - get_ram_bytes_to_allocate ]" RESET_COL " Allocating %.2f%% of RAM: %llu bytes [~ %llu GB]\n", percentage,
           bytes_to_allocate, bytes_to_allocate / (1024 * 1024 * 1024));
#endif
    return bytes_to_allocate;
}

uint64_t get_bytes_count_from_string(const char *str)
{
    const char last_char = str[strlen(str) - 1];
    uint64_t size = strtoull(str, NULL, 10);

    switch (last_char)
    {
        case 'k':
        case 'K':
            size *= 1024ULL;
            break;
        case 'M':
        case 'm':
            size *= 1024ULL * 1024ULL;
            break;
        case 'G':
        case 'g':
            size *= 1024ULL * 1024ULL * 1024ULL;
            break;
        case 'T':
        case 't':
            size *= 1024ULL * 1024ULL * 1024ULL * 1024ULL;
            break;
        default:
            fprintf(stderr, "Invalid size suffix: '%c'. Use M, G, or T.\n", last_char);
            exit(ERR_INVALID_ARGUMENTS);
    }

#ifdef DEBUG
    printf(GREEN "[ debug - get_bytes_count_from_string ]" RESET_COL " Size string: %s, Bytes: %llu\n", str, size);
#endif
    return size;
}