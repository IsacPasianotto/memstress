#include <stdlib.h>

#ifndef COUNT_MEM_BYTES_H
#define COUNT_MEM_BYTES_H

uint64_t get_ram_bytes_to_allocate(double percentage);
uint64_t get_bytes_count_from_string(const char *str);

#endif