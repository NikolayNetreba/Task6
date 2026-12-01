#pragma once

typedef int elem_t;
#define ELEM_PRINT(elem) fprintf(stderr, "%d\n", elem)
#define ELEM_POISON (-1) // Im filling data with this default value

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
