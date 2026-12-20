#include <stdint.h>
#include "../layer.h"
#include "../parameter.h"

#ifndef DENSE_H
#define DENSE_H

typedef struct {
    Parameter weights;
    Parameter biases;
    Matrix cached_activation;
} DenseLayer;

#endif // DENSE_H