#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include "binary_tree.h"

static t_node* node_create(char data) {
    t_node *node = (t_node*) malloc(sizeof(t_node));
    if (node != NULL) {
        node->data = data;
        node->left = NULL;
        node->right = NULL;
    }
    return node;
}

static void node_destroy(t_node *node) {
    if (node == NULL) return;
    node_destroy(node->left);
    node_destroy(node->right);
    free(node);
}

static void skip_spaces(const char **str) {
    while (**str != '\0' && isspace((unsigned char)**str)) {
        (*str)++;
    }
}


static bool parse_subtree(const char **str, t_node **out_node) {
    skip_spaces(str);
    if (**str != '(') return false;
    (*str)++;

    skip_spaces(str);
    if (**str == ')') {
        (*str)++;
        *out_node = NULL;
        return true;
    }

    if (!isalnum((unsigned char)**str)) return false;
    char value = **str;
    (*str)++;

    skip_spaces(str);
    if (**str != ',') return false;
    (*str)++;

    t_node *left = NULL;
    if (!parse_subtree(str, &left)) {
        return false;
    }

    skip_spaces(str);
    if (**str != ',') {
        node_destroy(left);
        return false;
    }
    (*str)++; 

    t_node *right = NULL;
    if (!parse_subtree(str, &right)) {
        node_destroy(left);
        return false;
    }

    skip_spaces(str);
    if (**str != ')') {
        node_destroy(left);
        node_destroy(right);
        return false;
    }
    (*str)++;

    t_node *node = node_create(value);
    if (node == NULL) {
        node_destroy(left);
        node_destroy(right);
        return false;
    }

    node->left = left;
    node->right = right;
    *out_node = node;
    return true;
}

static void pre_order_rec(const t_node *node) {
    if (node == NULL) return;
    printf("%c", node->data);
    pre_order_rec(node->left);
    pre_order_rec(node->right);
}

static void in_order_rec(const t_node *node) {
    if (node == NULL) return;
    in_order_rec(node->left);
    printf("%c", node->data);
    in_order_rec(node->right);
}

static void post_order_rec(const t_node *node) {
    if (node == NULL) return;
    post_order_rec(node->left);
    post_order_rec(node->right);
    printf("%c", node->data);
}

static t_node* find_node(t_node *node, char target) {
    if (node == NULL) return NULL;
    if (node->data == target) return node;

    t_node *found = find_node(node->left, target);
    if (found != NULL) return found;

    return find_node(node->right, target);
}

static int calculate_height(const t_node *node) {
    if (node == NULL) return -1;
    int left_h = calculate_height(node->left);
    int right_h = calculate_height(node->right);
    return (left_h > right_h ? left_h : right_h) + 1;
}

static void print_visual_rec(const t_node *node, int level) {
    if (node == NULL) return;
    print_visual_rec(node->right, level + 1);
    for (int i = 0; i < level; i++) {
        printf("    ");
    }
    printf("%c\n", node->data);
    print_visual_rec(node->left, level + 1);
}


t_binary_tree* tree_create_empty(void) {
    t_binary_tree *tree = (t_binary_tree*) malloc(sizeof(t_binary_tree));
    if (tree != NULL) {
        tree->root = NULL;
    }
    return tree;
}

void tree_destroy(t_binary_tree *tree) {
    if (tree == NULL) return;
    node_destroy(tree->root);
    free(tree);
}

bool tree_build_from_string(t_binary_tree *tree, const char *expr) {
    if (tree == NULL || expr == NULL) return false;

    const char *cursor = expr;
    t_node *new_root = NULL;

    if (!parse_subtree(&cursor, &new_root)) {
        return false;
    }

    skip_spaces(&cursor);
    if (*cursor != '\0') {
        node_destroy(new_root);
        return false;
    }

    node_destroy(tree->root);
    tree->root = new_root;
    return true;
}

void tree_print_pre_order(const t_binary_tree *tree) {
    if (tree == NULL) return;
    pre_order_rec(tree->root);
    printf("\n");
}

void tree_print_in_order(const t_binary_tree *tree) {
    if (tree == NULL) return;
    in_order_rec(tree->root);
    printf("\n");
}

void tree_print_post_order(const t_binary_tree *tree) {
    if (tree == NULL) return;
    post_order_rec(tree->root);
    printf("\n");
}

int tree_node_height(const t_binary_tree *tree, char target) {
    if (tree == NULL || tree->root == NULL) return -1;
    t_node *target_node = find_node(tree->root, target);
    if (target_node == NULL) return -1;
    return calculate_height(target_node);
}

void tree_print_visual(const t_binary_tree *tree) {
    if (tree == NULL) return;
    print_visual_rec(tree->root, 0);
}