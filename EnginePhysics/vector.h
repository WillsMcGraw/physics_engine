#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    float x_pos;
    float y_pos;
    float x_vel;
    float y_vel;
    float x_acc;
    float y_acc;
    float mass;
    bool is_main;
    bool is_tombstone;
} vector;

void vector_init(vector *vec, float x, float y, float m, bool main);
vector vector_add_vel(vector vec1, vector vec2);
vector vector_subtract_vel(vector vec1, vector vec2);
vector vector_multiply_vel(vector vec, float scalar);
vector vector_divide_vel(vector vec, float scalar);
vector vector_add_pos(vector vec1, vector vec2);
vector vector_subtract_pos(vector vec1, vector vec2);
vector vector_multiply_pos(vector vec, float scalar);
vector vector_divide_pos(vector vec, float scalar);
vector vector_negate_vel(vector vec);
vector vector_negate_pos(vector vec);
float vector_dot_vel(vector vec_1, vector vec_2);
float vector_scalar(vector vec);
void to_string(vector vec);

#endif