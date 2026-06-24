#ifndef MEMSTRESS_BW_EVALUATION_H
#define MEMSTRESS_BW_EVALUATION_H
#include <stdint.h>

#ifndef ITER_BW_ESTIMATION
#define ITER_BW_ESTIMATION 30
#endif

double estimate_bw(uint64_t size_to_alloc);

#endif