#ifndef UNIFORM_GRID_H
#define UNIFORM_GRID_H

#include "vector.h"
#include "record.h"
#include "config.h"
#include "min_max.h"
#include "basic_vector.h"
#include "vector_frame_pair.h"
#include <stdlib.h>
#include <math.h>
#include <stdio.h>

#define X_CELLS 40
#define Y_CELLS 20
#define MAX_VECTORS_IN_ONE_CELL 4

typedef struct {
    int x_index;
    int y_index;
    float cell_size;
    int *vector_indices;
    int num_vectors;
} u_cell;

typedef struct {
    int x_cells;
    int y_cells;
    u_cell **filled_cells;
    int num_filled_cells;
    u_cell ***cells;
    float width;
    float height;
    float cell_size;
    int num_balls;
    int max_num_balls;
} u_grid;

// Init Functions
u_grid *grid_init(int max_num_balls, int x_cells, int y_cells);
u_cell *cell_init(int x, int y, float cell_size);

// Main Functions
void insert(int vec_index, u_grid *grid);
void remove_vector(int vec_index, u_grid *grid);
void reset_grid(u_grid *grid);
void rebuild(u_grid *grid);
void grid_clean_up(u_grid *grid);
void check_collisions(u_grid *grid);
bool check_collision_pair(int vec1_index, int vec2_index);
static void handle_collision_pair(vector *vec1, vector *vec2);

#endif