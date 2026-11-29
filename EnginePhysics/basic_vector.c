#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "basic_vector.h"

void basic_vector_init(basic_vector *vec, float x_val, float y_val) {
    vec->x = x_val;
    vec->y = y_val;
}

void bv_to_string(basic_vector vec) {
    fprintf(stderr, "X: %d\nY: %d\n", vec.x, vec.y);
}