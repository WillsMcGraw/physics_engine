// Include statements
#include "uniform_grid.h"

// External variables
extern float ball_radius;

/**
 * A function to initialize a grid pointer
 */
u_grid *grid_init() {
    // Initialize basic fields
    u_grid *grid = malloc(sizeof(u_grid));
    grid->x_cells = X_CELLS;
    grid->y_cells = Y_CELLS;
    grid->num_filled_cells = 0;
    grid->width = SCREEN_WIDTH;
    grid->height = SCREEN_HEIGHT;
    grid->cell_size = 2 * ball_radius;

    // Malloc memory for all cells
    float size = grid->cell_size;
    for (int i = 0; i < X_CELLS; i++) {
        for (int k = 0; k < Y_CELLS; k++) {
            grid->cells[i][k] = cell_init(i, k, size);
        }
    }

    return grid;
}

/**
 * A function to initialize a cell pointer
 */
u_cell *cell_init(int x, int y, float cell_size) {
    u_cell *cell = malloc(sizeof(u_cell));
    cell->x_index = x;
    cell->y_index = y;
    cell->cell_size = cell_size;
    cell->num_vectors = 0;

    return cell;
}

/**
 * A function that inserts a vector into it's respective cell on the grid
 */
void insert(int vec_index, u_grid *grid) {
    // Pull the vector and calculate the indices of its respective grid cell
    vector vec = vec_array[vec_index];
    int x_index = (int) (vec.x_pos / grid->cell_size);
    int y_index = (int) (vec.y_pos / grid->cell_size);
    x_index = max_int(min_int(x_index, X_CELLS - 1), 0);
    y_index = max_int(min_int(y_index, Y_CELLS - 1), 0);

    // Pull the cell
    u_cell *cell = grid->cells[x_index][y_index];

    // If there are no vectors stored in the cell, the vector indices array 
    // needs to get allocated
    if (cell->num_vectors == 0) {
        cell->vector_indices = calloc(NUM_BALLS, sizeof(int));
    }

    // Store the new vector index and increment the count
    cell->vector_indices[cell->num_vectors] = vec_index;
    cell->num_vectors += 1;

    // Check to see if this cell is in the grid's filled cell list
    bool is_in_filled_cell_list = false;
    for (int i = 0; i < grid->num_filled_cells; i++) {
        if (grid->filled_cells[i] == cell) {
            is_in_filled_cell_list = true;
            break;
        }
    }

    // If it is not in the list, add it to the list.
    if (!is_in_filled_cell_list) {
        grid->filled_cells[grid->num_filled_cells] = cell;
        grid->num_filled_cells += 1;
    }
}

/**
 * A function that resets a grid to its base state
 */
void reset_grid(u_grid *grid) {
    // Iterate through the filled cells list and clear them all
    for (int i = 0; i < grid->num_filled_cells; i++) {
        // Pull the current filled cell
        u_cell *cell = grid->filled_cells[i];
        
        // Clear and reset the cell
        free(cell->vector_indices);
        cell->num_vectors = 0;
    }

    // Reset the filled_cells list
    grid->num_filled_cells = 0;
}

/**
 * A function to rebuild the entire grid
 */
void rebuild(u_grid *grid) {
    // Reset the grid
    reset_grid(grid);
    
    // Reinsert each vector into the grid
    for (int i = 0; i < NUM_BALLS; i++) {
        insert(i, grid);
    }
}

void check_collisions(u_grid *grid) {
    f_pair *frames = calloc((NUM_BALLS * (NUM_BALLS - 1)) / 2, sizeof(f_pair));
    int num_frames = 0;
    
    for (int i = 0; i < grid->num_filled_cells; i++) {
        // Pull current cell
        u_cell *cell = grid->filled_cells[i];

        // Calculate bounds for checking
        int left_bound = max_int(cell->x_index - 1, 0);
        int right_bound = min_int(cell->x_index + 1, X_CELLS - 1);
        int up_bound = max_int(cell->y_index - 1, 0);
        int down_bound = min_int(cell->y_index + 1, Y_CELLS - 1);

        // Create variables to store all the vector indices within bounds
        int num_cells = (right_bound - left_bound + 1) * (down_bound - up_bound + 1);
        int vec_indices_array[num_cells * MAX_VECTORS_IN_ONE_CELL];
        int num_vec_indices = 0;
        
        // Check each cell to craete list of vector indices within bounds
        for (int i = left_bound; i <= right_bound; i++) {
            for (int k = up_bound; k <= down_bound; k++) {
                u_cell curr_cell = *grid->cells[i][k];
                
                for (int j = 0; j < curr_cell.num_vectors; j++) {
                    vec_indices_array[num_vec_indices] = curr_cell.vector_indices[j];
                    num_vec_indices += 1;
                }
            }
        }

        // Check each possible pair to see if they're colliding. If they are,
        // handle the collision. Unefficient but unsure how to otherwise implement.
        for (int i = 0; i < num_vec_indices; i++) {
            for (int k = i + 1; k < num_vec_indices; k++) {
                f_pair pair = pair_init(vec_indices_array[i], vec_indices_array[k]);
                
                if (check_collision_pair(vec_indices_array[i], vec_indices_array[k])
                    && !contains_pair(pair, frames, num_frames)) {
                    handle_collision_pair(&vec_array[vec_indices_array[i]], &vec_array[vec_indices_array[k]]);
                    frames[num_frames] = pair;
                    num_frames += 1;
                }
            }
        }
    }

    free(frames);
}

/**
 * A function that checks a pair of vectors to see if they're colliding
 */
bool check_collision_pair(int vec1_index, int vec2_index) {
    // Pull vector data
    vector vec1 = vec_array[vec1_index];
    vector vec2 = vec_array[vec2_index];
    
    // Calculate the needed distances
    float actual_distance = sqrtf(powf(vec2.x_pos - vec1.x_pos, 2) + powf(vec2.y_pos - vec1.y_pos, 2));
    float minimum_distance = 2 * ball_radius;

    // True if colliding, false if not colliding
    return actual_distance <= minimum_distance;
}

/**
 * A helper method to handle vector collisions should they happen.
 */
static void handle_collision_pair(vector *vec1, vector *vec2) {
    

    
    // Calculate our normal and unit normal vector
    basic_vector normal_vector;
    basic_vector *norm_vec = &normal_vector;
    basic_vector_init(norm_vec, vec2->x_pos - vec1->x_pos, vec2->y_pos - vec1->y_pos);

    float distance = sqrtf(norm_vec->x * norm_vec->x + norm_vec->y * norm_vec->y);

    basic_vector unit_normal_vector;
    basic_vector *u_norm_vec = &unit_normal_vector;
    basic_vector_init(u_norm_vec, norm_vec->x / distance, norm_vec->y / distance);

    // Calculate unit tangent vector
    basic_vector unit_tangent_vector;
    basic_vector *u_tan_vec = &unit_tangent_vector;
    basic_vector_init(u_tan_vec, -1 * u_norm_vec->y, u_norm_vec->x);

    // Calculate normal speeds
    float vec1_normal_speed = vec1->x_vel * u_norm_vec->x + vec1->y_vel * u_norm_vec->y;
    float vec2_normal_speed = vec2->x_vel * u_norm_vec->x + vec2->y_vel * u_norm_vec->y;

    // Calculate tangent speeds
    float vec1_tangent_speed = vec1->x_vel * u_tan_vec->x + vec1->y_vel * u_tan_vec->y;
    float vec2_tangent_speed = vec2->x_vel * u_tan_vec->x + vec2->y_vel * u_tan_vec->y;

    // Calculate new normal vecotrs
    float vec1_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec2->mass * 1) * (vec2_normal_speed - vec1_normal_speed) ) / (vec1->mass + vec2->mass);
    float vec2_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec1->mass * 1) * (vec1_normal_speed - vec2_normal_speed) ) / (vec1->mass + vec2->mass);

    // Calculate new vectors
    vec1->x_vel = u_norm_vec->x * vec1_new_normal + u_tan_vec->x * vec1_tangent_speed;
    vec1->y_vel = u_norm_vec->y * vec1_new_normal + u_tan_vec->y * vec1_tangent_speed;

    vec2->x_vel = u_norm_vec->x * vec2_new_normal + u_tan_vec->x * vec2_tangent_speed;
    vec2->y_vel = u_norm_vec->y * vec2_new_normal + u_tan_vec->y * vec2_tangent_speed;

    // Calculate new positions
    // distance = sqrtf(vec1->x_pos * vec2->x_pos + vec1->y_pos * vec2->y_pos);
    // while(distance < 2 * ball_radius) {
        vec1->x_pos += vec1->x_vel;
        vec1->y_pos += vec1->y_vel;
        vec2->x_pos += vec2->x_vel;
        vec2->y_pos += vec2->y_vel;

    //     distance = sqrtf(vec1->x_pos * vec2->x_pos + vec1->y_pos * vec2->y_pos);
    // }

    // Reset acceleration
    vec1->x_acc = 0;
    vec1->y_acc = 0;

    vec2->x_acc = 0;
    vec2->y_acc = 0;
}







// #include "uniform_grid.h"
// #include "basic_vector.h"
// #include <stdio.h>

// #define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

// extern float ball_radius;

// /**
//  * A function to initialize a grid pointer
//  */
// u_grid *grid_init() {
//     u_grid *new_grid = malloc(sizeof(u_grid));
//     new_grid->x_cells = X_CELLS;
//     new_grid->y_cells = Y_CELLS;
//     new_grid->num_filled_cells = 0;
//     new_grid->width = SCREEN_WIDTH;
//     new_grid->height = SCREEN_HEIGHT;
//     new_grid->cell_size = 2 * ball_radius;

//     // Malloc memory for all cells
//     float size = new_grid->cell_size;
//     for (int i = 0; i < X_CELLS; i++) {
//         for (int k = 0; k < Y_CELLS; k++) {
//             new_grid->cells[i][k] = cell_init(i, k, size);
//         }
//     }

//     return new_grid;
// }

// /**
//  * A function to initialize a cell pointer
//  */
// cell *cell_init(int x, int y, float cell_size) {
//     cell *new_cell = malloc(sizeof(cell));
//     new_cell->x = (float)x;
//     new_cell->y = (float)y;
//     new_cell->cell_size = cell_size;
//     new_cell->num_vectors = 0;

//     return new_cell;
// }

// /**
//  * A function that inserts a vector into the grid at its corresponding location
//  */
// void insert(int index, u_grid *grid) {
//     // Calculate the corresponding cell position of the vecotr
//     int x_cell = (int) (vec_array[index].x_pos / grid->cell_size);
//     int y_cell = (int) (vec_array[index].y_pos / grid->cell_size);

//     // Add the vector into the corresponding cell
//     cell *curr_cell = grid->cells[x_cell][y_cell];
//     if (curr_cell->num_vectors == 0) {
//         curr_cell->vector_indices = calloc(MAX_VECTORS_IN_ONE_CELL, sizeof(int));
//     }
//     curr_cell->vector_indices[curr_cell->num_vectors] = index;
//     curr_cell->num_vectors += 1;

//     // Check if the corresponding cell is in the grid's filled_cells
//     // array. If not, add it
//     if (!is_cell_in_filled_cells(curr_cell, grid)) {
//         insert_cell(curr_cell, grid);
//     }
// }

// /**
//  * A function that loops through every occupied cell and calls 
//  * the clear_cell function.
//  */
// void full_clear(u_grid *grid) {
//     for (int i = 0; i < grid->num_filled_cells; i++) {
//         clear_cell(grid->filled_cells[i]);
//     }
//     grid->num_filled_cells = 0;
// }

// /**
//  * A simple helper function to clear an occupied cell
//  */
// static void clear_cell(cell *curr_cell) {
//     curr_cell->num_vectors = 0;
//     free(curr_cell->vector_indices);
// }

// void rebuild(u_grid *grid) {
//     full_clear(grid);

//     for (int i = 0; i < NUM_BALLS; i++) {
//         insert(i, grid);
//     }
// }

// /**
//  * A private helper function that checks if a cell is already in 
//  * the filled_cells field of the grid. True if yes, false if no
//  */
// static bool is_cell_in_filled_cells(cell *new_cell, u_grid *grid) {
//     // Iterate through the filled_cells array and check each if they 
//     // hold the same poitner as new_cell
//     for (int i = 0; i < grid->num_filled_cells; i++) {
//         if (grid->filled_cells[i] == new_cell) {
//             return true;
//         }
//     }
//     return false;
// }

// /**
//  * A private helper function to add a cell into the filled_cells
//  * field of the grid
//  */
// static void insert_cell(cell *new_cell, u_grid *grid) {
//     grid->filled_cells[grid->num_filled_cells] = new_cell;
//     grid->num_filled_cells += 1;
// }

// void check_collisions(u_grid *grid) {
//     for (int i = 0; i < grid->num_filled_cells; i++) {
//         cell *curr_cell = grid->filled_cells[i];
//         check_cell_collisions(curr_cell->x, curr_cell->y, grid);
//     }
// }

// static void check_cell_collisions(int x, int y, u_grid *grid) {
//     int left_bound = max_int(x - 1, 0);
//     int right_bound = min_int(x + 1, X_CELLS - 1);
//     int up_bound = max_int(y - 1, 0);
//     int down_bound = min_int(y + 1, Y_CELLS - 1);

//     int num_balls_to_check = 0;
//     int check_vector_indices[NUM_BALLS];

//     for (; left_bound <= right_bound; left_bound++) {
//         for (; up_bound <= down_bound; up_bound++) {
//             cell *curr_cell = grid->cells[left_bound][up_bound];
//             for (int i = 0; i < curr_cell->num_vectors; i++) {
//                 check_vector_indices[i] = curr_cell->vector_indices[i];
//                 num_balls_to_check++;
//             }
//         }

        
//     }

//     for (int i = 0; i < num_balls_to_check; i++) {
//         vector *vector_a = &vec_array[check_vector_indices[i]];
        
//         for (int k = i + 1; k < num_balls_to_check; k++) {
//             vector *vector_b = &vec_array[check_vector_indices[k]];

//             if (is_colliding(*vector_a, *vector_b)) {
//                 handle_collision(vector_a, vector_b);
//             }
//         }
//     }
// }

// /**
//  * A helper method that checks if two vectors are colliding. True if so, false if not
//  */
// static bool is_colliding(vector ball_1, vector ball_2) {
//     return pow(ball_1.x_pos - ball_2.x_pos, 2) + pow(ball_1.y_pos - ball_2.y_pos, 2) <= pow(2 * ball_radius, 2);
// }

// /**
//  * A helper method to handle vector collisions should they happen.
//  */
// static void handle_collision(vector *vec1, vector *vec2) {
//     // Calculate our normal and unit normal vector
//     basic_vector normal_vector;
//     basic_vector *norm_vec = &normal_vector;
//     basic_vector_init(norm_vec, vec2->x_pos - vec1->x_pos, vec2->y_pos - vec1->y_pos);
//     fprintf(stdout, "Normal Vector:\n");
//     bv_to_string(*norm_vec);

//     float distance = sqrtf(norm_vec->x * norm_vec->x + norm_vec->y * norm_vec->y);

//     basic_vector unit_normal_vector;
//     basic_vector *u_norm_vec = &unit_normal_vector;
//     basic_vector_init(u_norm_vec, norm_vec->x / distance, norm_vec->y / distance);
//     fprintf(stdout, "Unit Normal Vector:\n");
//     bv_to_string(*u_norm_vec);

//     // Calculate unit tangent vector
//     basic_vector unit_tangent_vector;
//     basic_vector *u_tan_vec = &unit_tangent_vector;
//     basic_vector_init(u_tan_vec, -1 * u_norm_vec->y, u_norm_vec->x);
//     fprintf(stdout, "Unit Tangent Vector:\n");
//     bv_to_string(*u_tan_vec);

//     // Calculate normal speeds
//     float vec1_normal_speed = vec1->x_vel * u_norm_vec->x + vec1->y_vel * u_norm_vec->y;
//     float vec2_normal_speed = vec2->x_vel * u_norm_vec->x + vec2->y_vel * u_norm_vec->y;

//     fprintf(stdout, "Vector 1 Normal Speed: %f\n", vec1_normal_speed);
//     fprintf(stdout, "Vector 2 Normal Speed: %f\n", vec2_normal_speed);

//     // Calculate tangent speeds
//     float vec1_tangent_speed = vec1->x_vel * u_tan_vec->x + vec1->y_vel * u_tan_vec->y;
//     float vec2_tangent_speed = vec2->x_vel * u_tan_vec->x + vec2->y_vel * u_tan_vec->y;

//     fprintf(stdout, "Vector 1 Tangent Speed: %f\n", vec1_tangent_speed);
//     fprintf(stdout, "Vector 2 Tangent Speed: %f\n", vec2_tangent_speed);

//     // Calculate new normal vecotrs
//     float vec1_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec2->mass * 1) * (vec2_normal_speed - vec1_normal_speed) ) / (vec1->mass + vec2->mass);
//     float vec2_new_normal = ( (vec1->mass * vec1_normal_speed) + (vec2->mass * vec2_normal_speed) + (vec1->mass * 1) * (vec1_normal_speed - vec2_normal_speed) ) / (vec1->mass + vec2->mass);

//     fprintf(stdout, "Vector 1 New Normal: %f\n", vec1_new_normal);
//     fprintf(stdout, "Vector 2 New Normal: %f\n\n", vec2_new_normal);

//     // Calculate new vectors
//     vec1->x_vel = u_norm_vec->x * vec1_new_normal + u_tan_vec->x * vec1_tangent_speed;
//     vec1->y_vel = u_norm_vec->y * vec1_new_normal + u_tan_vec->y * vec1_tangent_speed;

//     vec2->x_vel = u_norm_vec->x * vec2_new_normal + u_tan_vec->x * vec2_tangent_speed;
//     vec2->y_vel = u_norm_vec->y * vec2_new_normal + u_tan_vec->y * vec2_tangent_speed;

//     // Reset acceleration
//     vec1->x_acc = 0;
//     vec1->y_acc = 0;

//     vec2->x_acc = 0;
//     vec2->y_acc = 0;

//     to_string(*vec1);
//     to_string(*vec2);
// }

// static inline int min_int(int a, int b) {
//     return (a < b) ? a : b;
// }

// static inline int max_int(int a, int b) {
//     return (a > b) ? a : b;
// }
































// // /**
// //  * A private helper function to remove a cell from the filled_cells
// //  * field of the grid
// //  */
// // static void remove_cell(cell *removed_cell, u_grid *grid) {
// //     cell *curr_cell;
// //     for (int i = 0; i < grid->num_filled_cells; i++) {
// //         curr_cell = grid->filled_cells[i];
// //         if (curr_cell == removed_cell) {
// //             grid->num_filled_cells -= 1;
// //             grid->filled_cells[i] = grid->filled_cells[grid->num_filled_cells];
// //             return;
// //         }
// //     }
// // }















// // /**
// //  * A function to remove a vector from a certain cell in the grid
// //  */
// // void remove(int index, cell *curr_cell) {
// //     // Iterate through vector_indices to find the index that holds the desired index
// //     int curr_index = 0;
// //     int vector_index = -1;
// //     while (curr_index < curr_cell->num_vectors && curr_cell->vector_indices[curr_index] != index) {
// //         if (curr_cell->vector_indices[curr_index] == index) {
// //             vector_index = index;
// //             break;
// //         }
// //         else {
// //             curr_index += 1;
// //         }  
// //     }

// //     if ()

// //     // Decrement num_vectors
// //     curr_cell->num_vectors -= 1;

// //     // Free vector_indices if there are no more vector indices stored
// //     if (curr_cell->num_vectors == 0) {
// //         free(curr_cell->vector_indices);
// //         return;
// //     }
// //     // Else, fill any possible gaps made during removal
// //     curr_cell->vector_indices[curr_index] = curr_cell->vector_indices[curr_cell->num_vectors];
// // }