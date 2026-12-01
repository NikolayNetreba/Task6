#include "verify.h"
#include "Tree.h"
#include <stdio.h>

static const char* tree_error_str(Tree_error err) {
    switch (err) {
        case TREE_OK:            return "OK";
        case TREE_NULL_PTR:      return "Tree pointer is NULL";
        case TREE_LOOP:          return "Cycle or unreachable nodes detected";
        case TREE_BAD_FREE:      return "Invalid tree->free value";
        case TREE_BAD_CAPACITY:  return "Invalid tree->capacity value";
        case TREE_DATA_NULL:     return "tree->data is NULL";
        case TREE_NODE_VAL_NULL: return "Node value string is NULL";
        case NODE_BAD_CHILD:     return "Node child index is out of bounds";
        case TREE_HALF_LEAF:     return "Node has only one child (half-leaf)";
        case TREE_BAD_ROOT:      return "Invalid tree->root index";
        case TREE_ALLOC_ERR:     return "Memory allocation failed";
        case TREE_FILE_ERR:      return "File I/O error";
        default:                 return "Unknown error";
    }
}

void dump_error(Tree* tree, Tree_error err, int err_node, LocationInfo info){
    fprintf(stderr, "\n========== TREE ERROR ==========\n");
    fprintf(stderr, "Error:    [%d] %s\n", err, tree_error_str(err));
    fprintf(stderr, "Location: %s:%d in %s()\n", info.file, info.line, info.func);
    fprintf(stderr, "Object:   %s = %p\n\n", info.name, (const void*)tree);

    if (tree != NULL) {
        fprintf(stderr, "Tree:     root=%d, free=%d, capacity=%d, data=%p\n",
                tree->root, tree->free, tree->capacity, (const void*)tree->data);

        if (err_node >= 0 && tree->data != NULL && err_node < tree->capacity) {
            const Node* n = &tree->data[err_node];
            fprintf(stderr, "Bad node: idx=%d, val=%s, left=%d, right=%d\n",
                    err_node,
                    n->val ? n->val : "NULL",
                    n->left_child_idx,
                    n->right_child_idx);
        }
    }

    fprintf(stderr, "================================\n\n");
}

Tree_error node_verify(Tree* tree, int current_idx, int* err_node) {
    int left  = tree->data[current_idx].left_child_idx;
    int right = tree->data[current_idx].right_child_idx;
    *err_node = current_idx;

    if (tree->data[current_idx].val == NULL)
        return TREE_NODE_VAL_NULL;

    if (left < -1 || right < -1 || left >= tree->free || right >= tree->free)
        return NODE_BAD_CHILD;

    if ((left == -1) != (right == -1))
        return TREE_HALF_LEAF;

    if (left != -1 && left == right)
        return TREE_LOOP;

    *err_node = -1;
    return TREE_OK;
}

Tree_error dfs_verify(Tree* tree, int idx, int* visited, int* err_node) {
    if (idx == -1)
        return TREE_OK;

    (*visited)++;
    if (*visited > tree->free)
        return TREE_LOOP;

    Tree_error err = node_verify(tree, idx, err_node);
    if (err != TREE_OK)
        return err;

    err = dfs_verify(tree, tree->data[idx].left_child_idx, visited, err_node);
    if (err != TREE_OK)
        return err;

    return dfs_verify(tree, tree->data[idx].right_child_idx, visited, err_node);
}

Tree_error tree_verify(Tree* tree, LocationInfo info) {
    Tree_error err = TREE_OK;
    int err_node = -1;

    if (tree == NULL)
        err = TREE_NULL_PTR;
    else if (tree->capacity < 0)
        err = TREE_BAD_CAPACITY;
    else if (tree->free < 0 || tree->free > tree->capacity)
        err = TREE_BAD_FREE;
    else if (tree->capacity > 0 && tree->data == NULL)
        err = TREE_DATA_NULL;
    else if (tree->free == 0)
        err = (tree->root == -1) ? TREE_OK : TREE_BAD_ROOT;
    else if (tree->root < 0 || tree->root >= tree->free)
        err = TREE_BAD_ROOT;
    else {
        int visited = 0;
        err = dfs_verify(tree, tree->root, &visited, &err_node);

        if (visited != tree->free)
            err = TREE_LOOP;
    }

    if(err != TREE_OK)
        dump_error(tree, err, err_node, info);

    return err;
}
