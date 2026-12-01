#pragma once

#include "config.h"
#include <stdio.h>

typedef enum {
    TREE_OK,
    TREE_NULL_PTR,
    TREE_LOOP,
    TREE_BAD_FREE,
    TREE_BAD_CAPACITY,
    TREE_DATA_NULL,
    TREE_NODE_VAL_NULL,
    NODE_BAD_CHILD,
    TREE_HALF_LEAF,
    TREE_BAD_ROOT,
    TREE_ALLOC_ERR,
    TREE_FILE_ERR
} Tree_error;

typedef struct {
    const char* file;
    const char* func;
    int line;
    const char* name;
} LocationInfo;

Tree_error tree_verify(Tree* tree, LocationInfo info);
void dump_error(Tree* tree, Tree_error err, int err_node, LocationInfo info);

#ifdef DEBUG
#define TREE_VERIFY(tree) \
    tree_verify((tree), LocationInfo { __FILE__, __func__, __LINE__, #tree })

#define DUMP_ERR(tree, err) \
    dump_error((tree), (err), -1, LocationInfo { __FILE__, __func__, __LINE__, #tree })
#else
#define TREE_VERIFY(tree) (TREE_OK)
#define DUMP_ERR(tree, err)
#endif
