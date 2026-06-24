#ifndef MEMSTRESS_HOLD_MEMORY_CONSTANT_PATTERN_H
#define MEMSTRESS_HOLD_MEMORY_CONSTANT_PATTERN_H

#define CONST_WORD_PATTERN  0xAAAAAAAAAAAAAAAAULL
double hold_memory_constant_pattern(size_t size, unsigned int seconds);

#endif