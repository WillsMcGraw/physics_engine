#ifndef BASIC_VECTOR_H
#define BASIC_VECTOR_H

typedef struct {
    float x;
    float y;
} basic_vector;

void basic_vector_init(basic_vector *vec, float x, float y);
void bv_to_string(basic_vector);

#endif