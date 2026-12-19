// #include <stdlib.h>

// #include "linked_list.h"

// /**
//  * A function to initialize a linked list
//  */
// void ll_init(linked_list *list) {
//     list = malloc(sizeof(linked_list));
//     list->root = NULL;
//     list->size = 0;
// }

// /**
//  * A function to initialize a linked list node
//  */
// void ll_node_init(ll_node *node, vector vec) {
//     node = malloc(sizeof(ll_node));
//     node->item = vec;
//     node->next = NULL;
// }

// void add(linked_list *tree, vector vec) {
//     // Adding to an empty linked list
//     if (tree->size == 0) {
//         tree->root = malloc(sizeof(ll_node));
//         tree->root->item = vec;
//         tree->size += 1;
//     }
//     // Adding to a non-empty list
//     else {
//         ll_node *new_node = malloc(sizeof(ll_node));
//         new_node->item = vec;
//         new_node->next = tree->root;
//         tree->root = new_node;
//         tree->size += 1;
//     }
// }

// // void clear_list(linked_list *list) {
// // ll_node *curr = 
// // }