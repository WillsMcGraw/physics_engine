#ifndef PR_QUADTREE_H
#define PR_QUADTREE_H

#include "vector.h"

typedef struct quadnode {
    int x;
    int y;
    int width;
    int height;
    int item_num;
    vector *items[4];
    struct quadnode **children;
} quadnode;

typedef struct {
    quadnode *root;
    int size;
} pr_quadtree;

void quadtree_init(pr_quadtree *tree, int width, int height);
void quadnode_init(quadnode *nod, int x_coord, int y_coord, int width, int height);
void add(quadnode *node, vector *vec);
void clear_tree(pr_quadtree *tree);
void clear_tree_help(quadnode *node);

#endif