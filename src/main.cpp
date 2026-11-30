#include "Akinator.h"
#include "Tree.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
    const char* file_name = (argc == 2) ? argv[1] : "data.txt";

    char* file_buf = open_and_read_from_file(file_name);
    if (!file_buf) {
        return EXIT_FAILURE;
    }

    const char* ptr = file_buf;
    Tree tree = { 0 };
    initialization(&tree, &ptr);
    tree.root = build_tree(&tree, &ptr);

    free(file_buf);

    DUMP(tree, tree.root);

    UserOp op = NO_SAVE_OP;
    do {
        op = get_state();
        handle_op(&tree, op, file_name);
    } while (op != NO_SAVE_OP && op != SAVE_OP);

    tree_destroy(&tree);
    return 0;
}

