#include "parameter.h"

static inline void optimizer_step(Optimizer* optimizer, Matrix value, Matrix gradient) {
    assert(optimizer);
    optimizer->step(optimizer->data, value, gradient);
}

static inline void optimizer_free(Optimizer* optimizer) {
    assert(optimizer);
    optimizer->free(optimizer->data);
    *optimizer = (Optimizer){0};
}

Parameter parameter_new(uint64_t rows, uint64_t cols, Optimizer optimizer) {
    return (Parameter){
        .value     = mat_new(rows, cols),
        .gradient  = mat_new(rows, cols),
        .optimizer = optimizer,
    };
}

void parameter_step(Parameter* parameter) {
    assert(parameter);
    optimizer_step(&parameter->optimizer, parameter->value, parameter->gradient);
}

void parameter_free(Parameter* parameter) {
    assert(parameter);
    mat_free(&parameter->value);
    mat_free(&parameter->gradient);
    optimizer_free(&parameter->optimizer);
}