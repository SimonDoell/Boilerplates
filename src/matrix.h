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
typedef float(*for_each_func_t)(float value, uint64_t row, uint64_t col, void* user_data);

Matrix mat_new(uint64_t rows, uint64_t cols);
void mat_free(Matrix* m);
void mat_zero(Matrix m);
uint64_t mat_rows(const_Matrix m);
uint64_t mat_cols(const_Matrix m);
uint64_t mat_elem_count(const_Matrix m);

Matrix mat_copy(const_Matrix m);
void mat_copy_into(const_Matrix a, Matrix* b);
void mat_move_into(Matrix* a, Matrix* b);

float mat_at_const(const_Matrix m, uint64_t row, uint64_t col);
float* mat_at(Matrix m, uint64_t row, uint64_t col);
float mat_linear_at_const(const_Matrix m, uint64_t index);
float* mat_linear_at(Matrix m, uint64_t index);

void mat_reshape(Matrix* m, uint64_t rows, uint64_t cols);

bool mat_same_shape(const_Matrix a, const_Matrix b);

void mat_add (Matrix a, const_Matrix b);
void mat_sub (Matrix a, const_Matrix b);
void mat_mulf(Matrix m, float f);
void mat_divf(Matrix m, float f);

void mat_mul_into(const_Matrix a, const_Matrix b, Matrix* out, bool transpose_a, bool transpose_b, bool zero_out);

void mat_for_each(Matrix m, for_each_func_t for_each_func, void* user_data);

void mat_print(const_Matrix m, const char* optional_name);

typedef struct {
    uint8_t r, g, b;
} RGB;

static const RGB RED   = (RGB){255, 0, 0};
static const RGB GREEN = (RGB){0, 255, 0};
static const RGB BLUE  = (RGB){0, 0, 255};
static const RGB BLACK = (RGB){0, 0, 0};
static const RGB WHITE = (RGB){255, 255, 255};

static inline void colors_reset(void) {
    printf("\033[0m");
}

static inline void set_rgb_foreground(RGB rgb) {
    printf("\033[38;2;%d;%d;%dm", rgb.r, rgb.g, rgb.b);
}

static inline void set_rgb_background(RGB rgb) {
    printf("\033[48;2;%d;%d;%dm", rgb.r, rgb.g, rgb.b);
}

static inline void print_pixel_detailed(RGB tl, RGB tr, RGB bl, RGB br) {
    set_rgb_foreground(tl);
    set_rgb_background(bl);
    printf("▀");
    set_rgb_foreground(tr);
    set_rgb_background(br);
    printf("▀");
    colors_reset();
}

static inline float lerp(float p, float a, float b) {
    return a + (b - a) * p;
}

static inline float invlerp(float x, float a, float b) {
    return (x - a) / (b - a);
}

static inline float map(float x, float a, float b, float c, float d) {
    float p = invlerp(x, a, b);
    return lerp(p, c, d);
}

static inline float clamp(float x, float min, float max) {
    return (x > max ? max : (x < min ? min : x));
}

static inline float mapclamp(float x, float a, float b, float c, float d) {
    float p = clamp(invlerp(x, a, b), 0, 1);
    return lerp(p, c, d);
}

static inline RGB value_to_gradient(float value, float min, float max) {
    float value_norm = mapclamp(value, min, max, 0, 1);
    
    RGB rgb = {0};
    rgb.r = (uint8_t)mapclamp(value_norm, 0, 1, 0, 255);
    rgb.b = (uint8_t)mapclamp(value_norm, 0, 1, 255, 0);
    return rgb;
}

static inline void print_matrix_heatmap(const_Matrix m, float min, float max) {
    assert(m);
    assert(mat_rows(m) % 2 == 0);
    assert(mat_cols(m) % 2 == 0);

    for (uint32_t i = 0; i < mat_rows(m); i += 2) {
        for (uint32_t j = 0; j < mat_cols(m); j += 2) {
            RGB tl = value_to_gradient(mat_at_const(m, i + 0, j + 0), min, max);
            RGB tr = value_to_gradient(mat_at_const(m, i + 0, j + 1), min, max);
            RGB bl = value_to_gradient(mat_at_const(m, i + 1, j + 0), min, max);
            RGB br = value_to_gradient(mat_at_const(m, i + 1, j + 1), min, max);
            print_pixel_detailed(tl, tr, bl, br);
        }
        printf("\n");
    }
}

static inline float mat_random(float value, uint64_t row, uint64_t col, void* data) {
    (void)value; (void)row; (void)col; (void)data;
    return (float)rand() / (float)RAND_MAX;
}

static inline float mat_pow2(float value, uint64_t row, uint64_t col, void* data) {
    (void)row; (void)col; (void)data;
    return value * value;
}

static inline void clear_terminal(void) {
    printf("\033[3J\033[2J\033[H");
    fflush(stdout);
}


#endif // MATRIX_H