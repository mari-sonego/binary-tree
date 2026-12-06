#ifndef BINARY_TREE_H
#define BINARY_TREE_H

#include <stdbool.h>

typedef struct node {
    char data;
    struct node *left;
    struct node *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

t_binary_tree* tree_create_empty(void);
void tree_destroy(t_binary_tree *tree);

bool tree_build_from_string(t_binary_tree *tree, const char *expr);

void tree_print_pre_order(const t_binary_tree *tree);
void tree_print_in_order(const t_binary_tree *tree);
void tree_print_post_order(const t_binary_tree *tree);

int tree_node_height(const t_binary_tree *tree, char target);
void tree_print_visual(const t_binary_tree *tree);

#endif