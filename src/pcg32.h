#include "types.h"
#include <stdint.h>

#ifndef PCG32_H
#define PCG32_H

// minimal PCG32 code / (c) 2014 M.E. O'Neill / pcg-random.org
// Licensed under Apache License 2.0 (NO WARRANTY, etc. see website)

typedef struct {
    u64 state;
    u64 inc;
} pcg32_random_t;

static inline u32 pcg32_random(pcg32_random_t* rng) {
    if (!rng) return 0;
    u64 oldstate = rng->state;
    rng->state = oldstate * 6364136223846793005ULL + (rng->inc|1);
    u32 xorshifted = (u32)(((oldstate >> 18u) ^ oldstate) >> 27u);
    u32 rot = (u32)(oldstate >> 59u);
    return (xorshifted >> rot) | (xorshifted << ((-rot) & 31));
}

static inline void pcg32_seed(pcg32_random_t* rng, u64 seed) {
    rng->state = 0;
    rng->inc   = (53u << 1u) | 1u;
    pcg32_random(rng);
    rng->state += seed;
    pcg32_random(rng);
}

#endif