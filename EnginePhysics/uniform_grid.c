// Include statements
#include "uniform_grid.h"

// External variables
extern float ball_radius;
extern int num_vectors;

/**
 * A function to initialize a grid pointer
 */
u_grid *grid_init(int max_num_balls, int x_cells, int y_cells) {
    u_grid *grid = malloc(sizeof(u_grid));

    // Initialize basic fields
    grid->x_cells = x_cells;
    grid->y_cells = y_cells;
    grid->num_filled_cells = 0;
    grid->width = SCREEN_WIDTH;
    grid->height = SCREEN_HEIGHT;
    grid->cell_size = 2 * ball_radius;
    grid->max_num_balls = max_num_balls;
    grid->num_balls = 0;

    // Initialize the dynamically allocated arrays
    grid->filled_cells = calloc(max_num_balls, sizeof(u_cell *));
    u_cell ***arr = calloc(grid->x_cells, sizeof(u_cell *));
    for (int i = 0; i < grid->x_cells; i++) {
        arr[i] =  calloc(grid->y_cells, sizeof(u_cell *));
    } 
    grid->cells = arr;

    // Malloc memory for all cells
    float size = grid->cell_size;
    for (int i = 0; i < grid->x_cells; i++) {
        for (int k = 0; k < grid->y_cells; k++) {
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
    if (grid->num_balls >= grid->max_num_balls) {
        return;
    }

    // Pull the vector and calculate the indices of its respective grid cell
    vector vec = vec_array[vec_index];
    int x_index = (int) (vec.x_pos / grid->cell_size);
    int y_index = (int) (vec.y_pos / grid->cell_size);
    x_index = max_int(min_int(x_index, grid->x_cells - 1), 0);
    y_index = max_int(min_int(y_index, grid->y_cells - 1), 0);

    // Pull the cell
    u_cell *cell = grid->cells[x_index][y_index];

    // If there are no vectors stored in the cell, the vector indices array 
    // needs to get allocated
    if (cell->num_vectors == 0) {
        cell->vector_indices = calloc(MAX_VECTORS_IN_ONE_CELL, sizeof(int));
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

    grid->num_balls += 1;
}

/**
 * A function to remove a vector from the grid
 */
void remove_vector(int vec_index, u_grid *grid) {
    // No vectors that can be removed
    if (grid->num_balls == 0) {
        return;
    }

    // Iterate through every filled cell
    for (int i = 0; i < grid->num_filled_cells; i++) {
        u_cell *cell = grid->filled_cells[i];

        // Iterate through every vector within a filled cell
        for (int k = 0; k < cell->num_vectors; k++) {
            if (cell->vector_indices[k] == vec_index) {
                // The vector index is stored at the end of the list of vector_indices
                if (k == cell->num_vectors - 1) {
                    cell->num_vectors--;
                }

                // The vector index is the only index stored
                else if (cell->num_vectors == 1) {
                    cell->num_vectors = 0;
                    free(cell->vector_indices);
                }

                // Any other possibility
                else {
                    cell->num_vectors -= 1;
                    cell->vector_indices[k] = cell->vector_indices[cell->num_vectors];
                }

                grid->num_balls -= 1;


                // Return because it shouldn't be possible for any other cell to also hold the vector index
                return;
            }
        }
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

    // int old_num_balls = grid->num_balls;
    grid->num_balls = 0;
    
    // Reinsert each vector into the grid
    for (int i = 0; i < num_vectors; i++) {
        if (vec_array[i].is_tombstone) {
            continue;
        }

        insert(i, grid);
    }
}

/**
 * A clean up method to be called in order to free the resources of the grid
 */
void grid_clean_up(u_grid *grid) {
    reset_grid(grid);
    free(grid->filled_cells);
    for (int i = 0; i < grid->x_cells; i++) {
        for (int k = 0; k < grid->y_cells; k++) {
            free(grid->cells[i][k]);
        }
    }
}

void check_collisions(u_grid *grid) {
    f_pair *frames = calloc((grid->num_balls * (grid->num_balls - 1)) / 2, sizeof(f_pair));
    int num_frames = 0;
    
    for (int i = 0; i < grid->num_filled_cells; i++) {
        // Pull current cell
        u_cell *cell = grid->filled_cells[i];

        // Calculate bounds for checking
        int left_bound = max_int(cell->x_index - 1, 0);
        int right_bound = min_int(cell->x_index + 1, grid->x_cells - 1);
        int up_bound = max_int(cell->y_index - 1, 0);
        int down_bound = min_int(cell->y_index + 1, grid->y_cells - 1);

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
            // If the vector is "dead" (AKA a tombstone), skip over it
            if (vec_array[vec_indices_array[i]].is_tombstone) {
                continue;
            }

            for (int k = i + 1; k < num_vec_indices; k++) {
                // If the vector is "dead" (AKA a tombstone), skip over it
                if (vec_array[vec_indices_array[k]].is_tombstone) {
                    continue;
                }

                // Create a pair struct connecting our two vectors
                f_pair pair = pair_init(vec_indices_array[i], vec_indices_array[k]);
                
                // If the pair is colliding and the pair has not already been examined, handle the colliison
                if (check_collision_pair(vec_indices_array[i], vec_indices_array[k])
                    && !contains_pair(pair, frames, num_frames)) {

                    // Handle collision
                    handle_collision_pair(&vec_array[vec_indices_array[i]], &vec_array[vec_indices_array[k]]);

                    // Add it to the list of pair frames handled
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

    // If the vectors are already moving apart, do nothing
    float velocity_along_normal = ((vec2->x_vel - vec1->x_vel) * unit_normal_vector.x) + ((vec2->y_vel - vec1->y_vel) * unit_normal_vector.y);
    if (velocity_along_normal > 0.0f) {
        return;
    }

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