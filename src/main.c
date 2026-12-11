#include <stdio.h>
#include "matrix.h"

int main(void) {
    Matrix a = mat_new(10, 10);
    Matrix b = mat_new(10, 10);
    
    Matrix result = mat_new(10, 10);

    mat_mul_into(a, b, &result, false, false, true);

    mat_print(a, "A");

    mat_free(&result);
    mat_free(&a);
    mat_free(&b);
    return 0;
}