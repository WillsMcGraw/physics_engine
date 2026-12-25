#include <stdio.h>
#include <math.h>

#include "vector.h"

/**
 * A basic initialization function to give a vector x and y coordinates
 */
void vector_init(vector *vec, float x, float y, float m, bool main) {
    // Position init
    vec->x_pos = x;
    vec->y_pos = y;
    // Velocity init
    vec->x_vel = 0;
    vec->y_vel = 0;
    // Acceleration init
    vec->x_acc = 0;
    vec->y_acc= 0;
    // Mass init
    vec->mass = m;

    // Main init
    vec->is_main = main;

    // Tombstone init
    vec->is_tombstone = false;
}

/**
 * A basic addition function to add two vectors together and return a new vector
 */
vector vector_add_vel(vector vec1, vector vec2) {
    vec1.x_vel += vec2.x_vel;
    vec1.y_vel += vec2.y_vel;
    return vec1;
}

/**
 * A basic subtraction function to subtract vec2 from vec1 (vec1 - vec2)
 */
vector vector_subtract_vel(vector vec1, vector vec2) {
    vec1.x_vel -= vec2.x_vel;
    vec1.y_vel -= vec2.y_vel;
    return vec1;
}
/**
 * A basic multiplication function to multiply a vectors vectory by a scalar and return a new vector
 */
vector vector_multiply_vel(vector vec, float scalar) {
    vec.x_vel *= scalar;
    vec.y_vel *= scalar;
    return vec;
}
/**
 * A basic division function to divide two vectors velocity and return a new vector
 */
vector vector_divide_vel(vector vec, float scalar) {
    vec.x_vel /= scalar;
    vec.y_vel /= scalar;
    return vec;
}

/**
 * A basic addition function to add two vectors together and return a new vector
 */
vector vector_add_pos(vector vec1, vector vec2) {
    vec1.x_pos += vec2.x_pos;
    vec1.y_pos += vec2.y_pos;
    return vec1;
}

/**
 * A basic subtraction function to subtract vec2 from vec1 (vec1 - vec2)
 */
vector vector_subtract_pos(vector vec1, vector vec2) {
    vec1.x_pos -= vec2.x_pos;
    vec1.y_pos -= vec2.y_pos;
    return vec1;
}
/**
 * A basic multiplication function to multiply a vectors vectory by a scalar and return a new vector
 */
vector vector_multiply_pos(vector vec, float scalar) {
    vec.x_pos *= scalar;
    vec.y_pos *= scalar;
    return vec;
}
/**
 * A basic division function to divide two vectors velocity and return a new vector
 */
vector vector_divide_pos(vector vec, float scalar) {
    vec.x_pos /= scalar;
    vec.y_pos /= scalar;
    return vec;
}

/**
 * A basic negation function to negate a vector and return a new vector
 */
vector vector_negate_vel(vector vec) {
    return vector_multiply_vel(vec, -1);
}

/**
 * A basic negation function to negate a vector and return a new vector
 */
vector vector_negate_pos(vector vec) {
    return vector_multiply_pos(vec, -1);
}

/**
 * A function to calculate the dot product of two vectors' velocity vectors
 */
float vector_dot_vel(vector vec_1, vector vec_2) {
    return (float) vec_1.x_vel * vec_2.x_vel + vec_1.y_vel * vec_2.y_vel;
}

/**
 * A function to return the scalar representation of a vector
 */
float vector_scalar(vector vec) {
    return sqrtf((vec.x_vel * vec.x_vel) + (vec.y_vel * vec.y_vel));
}

void to_string(vector vec) {
    fprintf(stderr, "X Position: %f\nY Position: %f\nX velocity: %f\nY Velocity: %f\nX Acceleration: %f\nY Acceleration: %f\n\n", vec.x_pos, vec.y_pos, vec.x_vel, vec.y_vel, vec.x_acc, vec.y_acc);
}