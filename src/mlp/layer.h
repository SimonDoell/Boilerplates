#include <stdint.h>
#include "../matrix.h"

#ifndef LAYER_H
#define LAYER_H

typedef void(*Forward) (void* data, Matrix input, Matrix output, bool train);
typedef void(*Backward)(void* data, Matrix input, Matrix output);
typedef void(*Free)    (void* data);

typedef struct {
    void*    data;
    Forward  forward;
    Backward backward;
    
    uint32_t fan_in;
    uint32_t fan_out;
} Layer;

#endif // MLP_H