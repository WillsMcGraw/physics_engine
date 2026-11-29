// Libraries
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Header Files
#include "vector.h"
#include "basic_vector.h"
#include "raylib.h"

// Global Variables
float ball_acc = 10.0f; // 10 Pixels per second per second
float friction_acc = 3; // 3 Pixels per second per second
float ball_radius = 30; // 30 Pixel radius
float wall_bounce_factor = -0.95;
float ball_mass = 1;

void main (int argc, int* argv[]) {
    vector v1;
    vector v2;
    vector *vec1 = &v1;
    vector *vec2 = &v2;
    
    vector_init(vec1, 100, 100, 5, false);
    vector_init(vec2, 150, 150, 5, false);
    vec2->x_vel = -15;
    vec2->y_vel = -5;


    to_string(*vec1);
    to_string(*vec2);


    vec1->x_pos -= vec1->x_vel;
    vec1->y_pos -= vec1->y_vel;
    
    // Calculate our normal and unit normal vector
    basic_vector normal_vector;
    basic_vector *norm_vec = &normal_vector;
    basic_vector_init(norm_vec, vec2->x_pos - vec1->x_pos, vec2->y_pos - vec1->y_pos);
    fprintf(stderr, "Normal Vector:\n");
    bv_to_string(*norm_vec);

    float distance = sqrtf(norm_vec->x * norm_vec->x + norm_vec->y * norm_vec->y);

    basic_vector unit_normal_vector;
    basic_vector *u_norm_vec = &unit_normal_vector;
    basic_vector_init(u_norm_vec, norm_vec->x / distance, norm_vec->y / distance);
    fprintf(stderr, "Unit Normal Vector:\n");
    bv_to_string(*u_norm_vec);

    // calculate unit tangent vector
    basic_vector unit_tangent_vector;
    basic_vector *u_tan_vec = &unit_tangent_vector;
    basic_vector_init(u_tan_vec, -1 * u_norm_vec->y, u_norm_vec->x);
    fprintf(stderr, "Unit Tangent Vector:\n");
    bv_to_string(*u_tan_vec);

    // Calculate normal speeds
    float vec1_normal_speed = vec1->x_vel * u_norm_vec->x + vec1->y_vel * u_norm_vec->y;
    float vec2_normal_speed = vec2->x_vel * u_norm_vec->x + vec2->y_vel * u_norm_vec->y;

    fprintf(stdout, "Vector 1 Normal Speed: %f\n", vec1_normal_speed);
    fprintf(stdout, "Vector 2 Normal Speed: %f\n", vec2_normal_speed);

    // Calculate tangent speeds
    float vec1_tangent_speed = vec1->x_vel * u_tan_vec->x + vec1->y_vel * u_tan_vec->y;
    float vec2_tangent_speed = vec2->x_vel * u_tan_vec->x + vec2->y_vel * u_tan_vec->y;

    fprintf(stdout, "Vector 1 Tangent Speed: %f\n", vec1_tangent_speed);
    fprintf(stdout, "Vector 2 Tangent Speed: %f\n", vec2_tangent_speed);

    // Calculate new normal vecotrs
    float vec1_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec2->mass * 1) * (vec2_normal_speed - vec1_normal_speed) ) / (vec1->mass + vec2->mass);
    float vec2_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec1->mass * 1) * (vec1_normal_speed - vec2_normal_speed) ) / (vec1->mass + vec2->mass);

    fprintf(stdout, "Vector 1 New Normal: %f\n", vec1_new_normal);
    fprintf(stdout, "Vector 2 New Normal: %f\n\n", vec2_new_normal);

    // Calculate new vectors
    vec1->x_vel = u_norm_vec->x * vec1_new_normal + u_tan_vec->x * vec1_tangent_speed;
    vec1->y_vel = u_norm_vec->y * vec1_new_normal + u_tan_vec->y * vec1_tangent_speed;

    vec2->x_vel = u_norm_vec->x * vec2_new_normal + u_tan_vec->x * vec2_tangent_speed;
    vec2->y_vel = u_norm_vec->y * vec2_new_normal + u_tan_vec->y * vec2_tangent_speed;

    // Reset acceleration
    vec1->x_acc = 0;
    vec1->y_acc = 0;

    vec2->x_acc = 0;
    vec2->y_acc = 0;

    to_string(*vec1);
    to_string(*vec2);



    // vector normal_vector = vector_subtract_pos(*vec2, *vec1);
    // float distance = sqrtf(normal_vector.x_pos * normal_vector.x_pos + normal_vector.y_pos * normal_vector.y_pos);
    // vector unit_normal_vector = vector_divide_pos(normal_vector, distance);

    // fprintf(stdout, "Distance: %f\n\n", distance);

    // // Calculate unit tangent vector
    // vector unit_tangent_vector = unit_normal_vector;
    // float temp = unit_tangent_vector.x_pos;
    // unit_tangent_vector.x_vel = -1 * unit_tangent_vector.y_pos;
    // unit_tangent_vector.y_vel = temp;

    // fprintf(stdout, "Normal Vector: \n");
    // to_string(normal_vector);
    // fprintf(stdout, "Unit Normal Vector: \n");
    // to_string(unit_normal_vector);
    // fprintf(stdout, "Unit Tangent Vector: \n");
    // to_string(unit_tangent_vector);

    // // Calculate normal speeds
    // float vec1_normal_speed = vector_dot_vel(*vec1, unit_normal_vector);
    // float vec2_normal_speed = vector_dot_vel(*vec2, unit_normal_vector);

    // fprintf(stdout, "Vector 1 Normal Speed: %f\n", vec1_normal_speed);
    // fprintf(stdout, "Vector 2 Normal Speed: %f\n", vec2_normal_speed);

    // // Calculate tangent speeds
    // float vec1_tangent_speed = vector_dot_vel(*vec1, unit_tangent_vector);
    // float vec2_tangent_speed = vector_dot_vel(*vec2, unit_tangent_vector);

    // fprintf(stdout, "Vector 1 Tangent Speed: %f\n", vec1_tangent_speed);
    // fprintf(stdout, "Vector 2 Tangent Speed: %f\n", vec2_tangent_speed);

    // Calculate new normal vecotrs
    // float vec1_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec2->mass * 1) * (vec2_normal_speed - vec1_normal_speed) ) / (vec1->mass + vec2->mass);
    // float vec2_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec1->mass * 1) * (vec1_normal_speed - vec2_normal_speed) ) / (vec1->mass + vec2->mass);

    // fprintf(stdout, "Vector 1 New Normal: %f\n", vec1_new_normal);
    // fprintf(stdout, "Vector 2 New Normal: %f\n\n", vec2_new_normal);

    // Calculate new vectors
    // *vec1 = vector_add_vel(vector_multiply_vel(unit_normal_vector, vec1_new_normal), vector_multiply_vel(unit_tangent_vector, vec1_tangent_speed));
    // *vec2 = vector_add_vel(vector_multiply_vel(unit_normal_vector, vec2_new_normal), vector_multiply_vel(unit_tangent_vector, vec2_tangent_speed));

    // Reset the acceleration for both balls
    // vec1->x_acc = 0;
    // vec1->y_acc = 0;

    // vec2->x_acc = 0;
    // vec2->y_acc = 0;

    // to_string(*vec1);
    // to_string(*vec2);
}