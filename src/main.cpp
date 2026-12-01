
#include "akinator.h"
#include "tree.h"
#include "verify.h"
#include <stdio.h>
#include <stdlib.h>

void test_2_TREE_LOOP(Tree* tree) {
    tree->data[1].left_child_idx = 0;
}

void test_3_BAD_FREE(Tree* tree) {
    tree->free = 100000;
}

void test_4_BAD_CAPACITY(Tree* tree) {
    tree->capacity = -10;
}

void test_5_DATA_NULL(Tree* tree) {
    tree->data = NULL;
}

void test_6_NODE_VAL_NULL(Tree* tree) {
    tree->data[0].val = NULL;
}

void test_7_BAD_CHILD(Tree* tree) {
    tree->data[0].left_child_idx = 10000;
}

void test_8_HALF(Tree* tree) {
    tree->data[1].left_child_idx = -1;
}

void test_9_BAD_ROOT(Tree* tree) {
    tree->root = -10;
}

int main(int argc, char* argv[]) {
    const char* file_name = (argc == 2) ? argv[1] : "data.txt";

    char* file_buf = open_and_read_from_file(file_name);
    if (!file_buf) {
        DUMP_ERR(NULL, TREE_FILE_ERR);
        return EXIT_FAILURE;
    }

    const char* ptr = file_buf;
    Tree tree = { 0 };

    if (initialization(&tree, &ptr) != TREE_OK) {
        free(file_buf);
        return EXIT_FAILURE;
    }

    tree.root = build_tree(&tree, &ptr);

    free(file_buf);

    // test_2_TREE_LOOP(&tree);
    // test_3_BAD_FREE(&tree);
    // test_4_BAD_CAPACITY(&tree);
    // test_5_DATA_NULL(&tree);
    // test_6_NODE_VAL_NULL(&tree);
    // test_7_BAD_CHILD(&tree);
    // test_8_HALF(&tree);
    // test_9_BAD_ROOT(&tree);

    if (TREE_VERIFY(&tree) != TREE_OK) {
        tree_destroy(&tree);
        return EXIT_FAILURE;
    }

    UserOp op = NO_SAVE_OP;
    do {
        op = get_state();
        handle_op(&tree, op, file_name);
    } while (op != NO_SAVE_OP && op != SAVE_OP);

    tree_destroy(&tree);
    return 0;
}
