#ifndef MEMSTRESS_HOLD_MEMORY_BITFLIP_CASE_H
#define MEMSTRESS_HOLD_MEMORY_BITFLIP_CASE_H

#include <stdlib.h>

// pattern1: all 0 --  pattern2: all 1
#define CONST_BITFLIP_PATTERN1  0x0000000000000000ULL
#define CONST_BITFLIP_PATTERN2  0xFFFFFFFFFFFFFFFFULL

double hold_memory_bitflip(size_t size, unsigned int seconds);

#endif