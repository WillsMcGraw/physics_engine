#ifndef VECTOR_FRAME_PAIR_H
#define VECTOR_FRAME_PAIR_H

typedef struct {
    int vector1_index;
    int vector2_index;
} f_pair;

f_pair pair_init(int vec1, int vec2);
bool contains_pair(f_pair pair, f_pair *pair_list, int list_size);

#endif