#ifndef UNIFORM_GRID_H
#define UNIFORM_GRID_H

#include "vector.h"
#include "record.h"
#include "config.h"
#include <stdlib.h>
#include <math.h>

#define X_CELLS 14
#define Y_CELLS 7
#define MAX_VECTORS_IN_ONE_CELL 4

typedef struct {
    float x;
    float y;
    float cell_size;
    int *vector_indices;
    int num_vectors;
} cell;

typedef struct {
    int x_cells;
    int y_cells;
    cell *filled_cells[NUM_BALLS];
    int num_filled_cells;
    cell *cells[X_CELLS][Y_CELLS];
    float width;
    float height;
    float cell_size;
} u_grid;

u_grid *grid_init();
cell *cell_init(int x, int y, float cell_size);
void insert(int index, u_grid *grid);
void full_clear(u_grid *grid);
static void clear_cell(cell *curr_cell);
void rebuild(u_grid *grid);
static bool is_cell_in_filled_cells(cell *new_cell, u_grid *grid);
static void insert_cell(cell *new_cell, u_grid *grid);

#endif