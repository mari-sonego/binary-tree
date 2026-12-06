#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "binary_tree.h"

#define MAX_LINE 1024

static void trim_newline(char *str) {
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        str[--len] = '\0';
    }
}

int main(void) {
    t_binary_tree *tree = tree_create_empty();
    if (tree == NULL) {
        fprintf(stderr, "Erro ao alocar memoria para a arvore.\n");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        trim_newline(line);

        if (strcmp(line, "exit") == 0) {
            break;
        } else if (strncmp(line, "create ", 7) == 0) {
            const char *expr = line + 7;
            if (!tree_build_from_string(tree, expr)) {
                printf("invalid\n");
            }
        } else if (strcmp(line, "pre") == 0) {
            tree_print_pre_order(tree);
        } else if (strcmp(line, "in") == 0) {
            tree_print_in_order(tree);
        } else if (strcmp(line, "post") == 0) {
            tree_print_post_order(tree);
        } else if (strncmp(line, "height ", 7) == 0) {
            const char *arg = line + 7;
            while (*arg != '\0' && isspace((unsigned char)*arg)) arg++;
            if (*arg != '\0') {
                int h = tree_node_height(tree, *arg);
                if (h >= 0) {
                    printf("%d\n", h);
                } else {
                    printf("invalid\n");
                }
            }
        } else if (strcmp(line, "print") == 0) {
            tree_print_visual(tree);
        }
    }

    tree_destroy(tree);
    return EXIT_SUCCESS;
}