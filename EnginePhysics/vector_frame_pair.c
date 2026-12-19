#include "vector_frame_pair.h"

f_pair pair_init(int vec1, int vec2) {
    f_pair pair;
    pair.vector1_index = vec1;
    pair.vector2_index = vec2;
    return pair;
}

/**
 * A function that checks if a list of frame pairs holds a specific frame pair.
 */
bool contains_pair(f_pair pair, f_pair *pair_list, int list_size) {
    for (int i = 0; i < list_size; i++) {
        f_pair curr_pair = pair_list[i];

        // Check each pair, if they match, return true
        if ((pair.vector1_index == curr_pair.vector1_index 
            && pair.vector2_index == curr_pair.vector2_index)
            || (pair.vector1_index == curr_pair.vector2_index 
            && pair.vector2_index == curr_pair.vector1_index)) {
            return true;
        }
    }

    // If there are no matches, return false
    return false;
}