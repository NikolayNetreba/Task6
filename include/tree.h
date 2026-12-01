#pragma once

#include "config.h"
#include "verify.h"
#include <stddef.h>

const size_t BUFFER_SIZE = 128;
#define BUF_SIZE "127"

char* open_and_read_from_file(const char* file_name);
Tree_error initialization(Tree* tree, const char** ptr);
int build_tree(Tree* tree, const char** ptr);
Tree_error expand_tree(Tree* tree);
void fill_node(Tree* tree, int* child_idx, const char* val);
void tree_destroy(Tree* tree);

void text_dump(Tree tree, int idx);
void show_tree(Tree* tree);
void save_exit(Tree* tree, const char* file_name);
