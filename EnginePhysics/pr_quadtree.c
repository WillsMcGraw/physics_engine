#include <stdlib.h>

#include "pr_quadtree.h"

const int UPPER_LEFT = 0;
const int UPPER_RIGHT = 1;
const int LOWER_LEFT = 2;
const int LOWER_RIGHT = 3;

/**
 * A method to initialize a quad tree with a size of 0 and an empty root
 */
void quadtree_init(pr_quadtree *tree, int width, int height) {
    tree->size = 0;
    tree->root = malloc(sizeof(quadnode));
    quadnode_init(tree->root, 0, 0, width, height);

}

/**
 * A method to initialize an empty quadnode covering the given coordinates
 */
void quadnode_init(quadnode *node, int x_coord, int y_coord, int width, int height) {
    node->x = x_coord;
    node->y = y_coord;
    node->width = width;
    node->height = height;
    node->item_num = 0;
    node->items = calloc(4, sizeof(vector));
    node->children = NULL;
}

void add(quadnode *node, vector *vec) {
    if (node->children != NULL) {
        if (vec->x_pos < node->width / 2) {
                if (vec->y_pos < node->height / 2) {
                    add(node->children[UPPER_LEFT], vec);
                    return;
                }
                else {
                    add(node->children[LOWER_LEFT], vec);
                    return;
                }
            }
            else {
                if (vec->y_pos < node->height / 2) {
                    add(node->children[UPPER_RIGHT], vec);
                    return;
                }
                else {
                    add(node->children[LOWER_RIGHT], vec);
                    return;
                }
            }
    }
    
    if (node->item_num < 4) {
        node->items[node->item_num] = vec;
        node->item_num += 1;
    }
    else {
        // New children
        node->children = calloc(4, sizeof(quadnode));
        quadnode *upper_left;
        quadnode *upper_right;
        quadnode *lower_left;
        quadnode *lower_right;

        // Initialize all the new children
        quadnode_init(upper_left, node->x, node->y, node->width / 2, node->height / 2);
        quadnode_init(upper_right, node->width / 2, node->y, node->width, node->height / 2);
        quadnode_init(lower_left, node->x, node->height / 2, node->width / 2, node->height);
        quadnode_init(lower_right, node->width / 2, node->height / 2, node->width, node->height);

        // Sort the current items into the new children
        for (int i = 0; i < 4; i += 1) {
            if (node->items[i]->x_pos < node->width / 2) {
                if (node->items[i]->y_pos < node->height / 2) {
                    add(upper_left, vec);
                }
                else {
                    add(lower_left, vec);
                }
            }
            else {
                if (node->items[i]->y_pos < node->height / 2) {
                    add(upper_right, vec);
                }
                else {
                    add(lower_right, vec);
                }
            }
        }
    }
}

/**
 * A method to free the entirety of a quadtree
 */
void clear_tree(pr_quadtree *tree) {
    clear_tree_help(tree->root);
    free(tree);
}

/**
 * A recursive helper method that frees the nodes within a quadtree=
 */
void clear_tree_help(quadnode *node) {
    quadnode *curr = node;
    
    for (int i = 0; i < 4; ) {
        while(curr->children != NULL) {
            clear_tree_help(curr->children[i]);
        }
        free(curr);
    }
}