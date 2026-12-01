#pragma once

#include "tree.h"

typedef enum {
    GUESS_OP,
    DEFINITION_OP,
    COMPARE_OP,
    SHOW_OP,
    SAVE_OP,
    NO_SAVE_OP
} UserOp;

UserOp get_state(void);
void handle_op(Tree* tree, UserOp op, const char* file_name);
