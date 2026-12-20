#include <stdint.h>
#include "../matrix.h"

#ifndef PARAMETER_H
#define PARAMETER_H

typedef void(*OptimizerStep)(void* data, Matrix value, Matrix gradient);
typedef void(*OptimizerFree)(void* data);

typedef struct {
    void* data;
    OptimizerStep step;
    OptimizerFree free;
} Optimizer;

typedef struct {
    Matrix value;
    Matrix gradient;
    Optimizer optimizer;
} Parameter;

Parameter parameter_new(uint64_t rows, uint64_t cols, Optimizer optimizer);
void parameter_step(Parameter* parameter);
void parameter_free(Parameter* parameter);

#endif // PARAMETER_H