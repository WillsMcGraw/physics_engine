#include <stdlib.h>

#include "pr_quadtree.h"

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
                    add_to_empty(upper_left, node->items[i]);
                }
                else {
                    add_to_empty(lower_left, node->items[i]);
                }
            }
            else {
                if (node->items[i]->y_pos < node->height / 2) {
                    add_to_empty(upper_right, node->items[i]);
                }
                else {
                    add_to_empty(lower_right, node->items[i]);
                }
            }
        }
    }
}

void add_to_empty(quadnode *node, vector *vec) {
    node->items[0] = vec;
    node->item_num += 1;
}

// TODO: Do this shit w recursion dumbass
void clear_tree(pr_quadtree *tree) {
    quadnode *curr = tree->root;
    
    for (int i = 0; i < 4; ) {
        while(curr->children != NULL) {
            curr = curr->children[i];
        }
    }
}