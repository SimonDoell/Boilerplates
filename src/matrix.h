#include <stdio.h>
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#ifndef MATRIX_H
#define MATRIX_H

typedef struct Matrix* Matrix;
typedef const struct Matrix* const_Matrix;

Matrix mat_new(uint64_t rows, uint64_t cols);
void mat_free(Matrix* m);
void mat_zero(Matrix m);
uint64_t mat_rows(Matrix m);
uint64_t mat_cols(Matrix m);
uint64_t mat_elem_count(const_Matrix m);

float mat_at_const(const_Matrix m, uint64_t row, uint64_t col);
float* mat_at(Matrix m, uint64_t row, uint64_t col);

void mat_reshape(Matrix* m, uint64_t rows, uint64_t cols);

bool mat_same_shape(const_Matrix a, const_Matrix b);

void mat_add (Matrix a, const_Matrix b);
void mat_sub (Matrix a, const_Matrix b);
void mat_mulf(Matrix m, float f);
void mat_divf(Matrix m, float f);

void mat_mul_into(const_Matrix a, const_Matrix b, Matrix* out, bool transpose_a, bool transpose_b, bool zero_out);

void mat_print(const_Matrix m, const char* optional_name);

#endif // MATRIX_H