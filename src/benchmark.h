#include <time.h>

#ifndef BENCHMARK_H
#define BENCHMARK_H

static inline double GetCurrentSeconds(void) {
    return (double)clock()/(double)CLOCKS_PER_SEC;
}

#endif // BENCHMARK_H