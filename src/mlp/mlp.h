#include <stdint.h>
#include "../matrix.h"
#include "layer.h"

#ifndef MLP_H
#define MLP_H

typedef struct {
    Layer* layers;
    uint32_t layer_count;
} MLP;

#endif // MLP_H