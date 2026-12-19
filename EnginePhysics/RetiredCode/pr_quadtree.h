// #ifndef PR_QUADTREE_H
// #define PR_QUADTREE_H

// #include "vector.h"

// typedef struct quadnode {
//     int x;
//     int y;
//     int width;
//     int height;
//     int item_num;
//     vector *items;
//     struct quadnode **children;
//     bool is_leaf;
// } quadnode;

// typedef struct {
//     quadnode *root;
//     int size;
// } pr_quadtree;

// pr_quadtree *quadtree_init(int width, int height);
// quadnode *quadnode_init(int x_coord, int y_coord, int width, int height);
// void add(quadnode *node, vector vec);
// void clear_tree(pr_quadtree *tree);
// void clear_tree_help(quadnode *node);

// #endif