#pragma once

#include <stddef.h>

const size_t BUFFER_SIZE = 128;
#define BUF_SIZE "127"

typedef struct {
    const char* val;
    int left_child_idx;
    int right_child_idx;
} Node;

typedef struct {
    Node* data;
    int free;
    int capacity;
    int root;
} Tree;

#define DUMP(tree, idx)                                 \
    do {                                                \
        printf("==================================\n"); \
        text_dump((tree), (idx));                       \
        printf("==================================\n"); \
    } while (0)

char* open_and_read_from_file(const char* file_name);
void initialization(Tree* tree, const char** ptr);
int build_tree(Tree* tree, const char** ptr);
void expand_tree(Tree* tree);
void fill_node(Tree* tree, int* child_idx, const char* val);
void tree_destroy(Tree* tree);

void text_dump(Tree tree, int idx);
void show_tree(Tree* tree);
void save_exit(Tree* tree, const char* file_name);
