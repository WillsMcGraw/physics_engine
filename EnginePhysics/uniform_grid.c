#include "uniform_grid.h"

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

extern float ball_radius;
extern vector vectors_array[];


/**
 * A function to initialize a grid pointer
 */
u_grid *grid_init() {
    u_grid *new_grid = malloc(sizeof(u_grid));
    new_grid->x_cells = X_CELLS;
    new_grid->y_cells = Y_CELLS;
    new_grid->num_filled_cells = 0;
    new_grid->width = SCREEN_WIDTH;
    new_grid->height = SCREEN_HEIGHT;
    new_grid->cell_size = 2 * ball_radius;

    // Malloc memory for all cells
    int size = new_grid->cell_size;
    for (int i = 0; i < X_CELLS; i++) {
        for (int k = 0; k < Y_CELLS; k++) {
            new_grid->cells[i][k] = cell_init(i, k, size);
        }
    }

    return new_grid;
}

/**
 * A function to initialize a cell pointer
 */
cell *cell_init(int x, int y, int cell_size) {
    cell *new_cell = malloc(sizeof(cell));
    new_cell->x = (float)x;
    new_cell->y = (float)y;
    new_cell->cell_size = cell_size;
    new_cell->num_vectors = 0;
    return new_cell;
}

/**
 * A function that inserts a vector into the grid at its corresponding location
 */
void insert(int index, u_grid *grid) {
    // Calculate the corresponding cell position of the vecotr
    int x_cell = vectors_array[index]->vec.x_pos / grid->cell_size;
    int y_cell = vectors_array[index]->vec.y_pos / grid->cell_size;

    // Add the vector into the corresponding cell
    cell *curr_cell = grid->cells[x_cell][y_cell];
    if (curr_cell->num_vectors == 0) {
        curr_cell->vector_indices = calloc(MAX_VECTORS_IN_ONE_CELL, sizeof(int));
    }
    curr_cell->vector_indices[curr_cell->num_vectors] = index;
    curr_cell->num_vectors += 1;

    // Check if the corresponding cell is in the grid's filled_cells
    // array. If not, add it
    if (!is_cell_in_filled_cells(curr_cell, grid)) {
        insert_cell(curr_cell, grid);
    }
}

void rebuild(u_grid *grid) {

}

/**
 * A private helper function that checks if a cell is already in 
 * the filled_cells field of the grid. True if yes, false if no
 */
static bool is_cell_in_filled_cells(cell *new_cell, u_grid *grid) {
    // Iterate through the filled_cells array and check each if they 
    // hold the same poitner as new_cell
    for (int i = 0; i < grid->num_filled_cells; i++) {
        if (grid->filled_cells[i] == new_cell) {
            return true;
        }
    }
    return false;
}

/**
 * A private helper function to add a cell into the filled_cells
 * field of the grid
 */
static void insert_cell(cell *new_cell, u_grid *grid) {
    grid->filled_cells[grid->num_filled_cells] = new_cell;
    grid->num_filled_cells += 1;
}