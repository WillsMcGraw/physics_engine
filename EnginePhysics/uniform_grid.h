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
    u_cell *filled_cells[NUM_BALLS];
    int num_filled_cells;
    u_cell *cells[X_CELLS][Y_CELLS];
    float width;
    float height;
    float cell_size;
} u_grid;

// Init Functions
u_grid *grid_init();
u_cell *cell_init(int x, int y, float cell_size);

// Main Functions
void insert(int vec_index, u_grid *grid);
void reset_grid(u_grid *grid);
void rebuild(u_grid *grid);
void check_collisions(u_grid *grid);
bool check_collision_pair(int vec1_index, int vec2_index);
static void handle_collision_pair(vector *vec1, vector *vec2);

// u_grid *grid_init();
// u_cell *cell_init(int x, int y, float cell_size);
// void insert(int index, u_grid *grid);
// void full_clear(u_grid *grid);
// static void clear_cell(u_cell *curr_cell);
// void rebuild(u_grid *grid);
// static bool is_cell_in_filled_cells(u_cell *new_cell, u_grid *grid);
// static void insert_cell(u_cell *new_cell, u_grid *grid);
// void check_collisions(u_grid *grid);
// static void check_cell_collisions(int x, int y, u_grid *grid);
// static bool is_colliding(vector ball_1, vector ball_2);
// static void handle_collision(vector *vec1, vector *vec2);
// static inline int min_int(int a, int b);
// static inline int max_int(int a, int b);

#endif