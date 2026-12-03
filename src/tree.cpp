#include "tree.h"
#include "verify.h"
#include <assert.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

void text_dump(Tree tree, int idx) {
    if (idx == -1)
        return;
    printf("node: %s\n", tree.data[idx].val);
    printf("left: %d, right: %d\n", tree.data[idx].left_child_idx, tree.data[idx].right_child_idx);

    text_dump(tree, tree.data[idx].left_child_idx);
    text_dump(tree, tree.data[idx].right_child_idx);
}

Tree_error expand_tree(Tree* tree) {
    TREE_VERIFY(tree);

    int new_cap = tree->capacity * 2 + 1;
    Node* new_data = (Node*)realloc(tree->data, (size_t)new_cap * sizeof(Node));
    if (!new_data) {
        DUMP_ERR(tree, TREE_ALLOC_ERR);
        return TREE_ALLOC_ERR;
    }

    tree->data = new_data;
    tree->capacity = new_cap;

    return TREE_OK;
}

int build_tree(Tree* tree, const char** ptr) {
    assert(tree);
    assert(ptr);

    int offset = 0;

    char val_buffer[BUFFER_SIZE] = { };
    if (sscanf(*ptr, " (\"%" BUF_SIZE "[^\"]\"%n", val_buffer, &offset) == 1) {
        *ptr += offset;
        if (strcmp(val_buffer, "nil") == 0) {
            sscanf(*ptr, " )%n", &offset);
            *ptr += offset;
            return -1;
        }
        if (tree->free >= tree->capacity) {
            if (expand_tree(tree) != TREE_OK)
                return -1;
        }
        int current = tree->free;
        tree->free += 1;

        tree->data[current].val = strdup(val_buffer);
        tree->data[current].left_child_idx = build_tree(tree, ptr);
        tree->data[current].right_child_idx = build_tree(tree, ptr);

        offset = 0;
        sscanf(*ptr, " )%n", &offset);
        *ptr += offset;

        return current;
    }

    return -1;
}

char* open_and_read_from_file(const char* file_name) {
    assert(file_name);

    int fd = open(file_name, O_RDONLY);
    if (fd < 0) {
        perror("Error opening file");
        return NULL;
    }

    struct stat file_info = { };
    if (fstat(fd, &file_info) < 0) {
        perror("Error getting file info");
        close(fd);
        return NULL;
    }

    off_t size = file_info.st_size + 1;

    char* buffer = (char*)calloc(size, sizeof(char));
    if (!buffer) {
        perror("Error allocating memory");
        close(fd);
        return NULL;
    }

    if (read(fd, buffer, size) < 0) {
        perror("Error reading from file");
        close(fd);
        return NULL;
    }
    close(fd);

    return buffer;
}

Tree_error initialization(Tree* tree, const char** ptr) {
    assert(tree);
    assert(ptr);

    int offset = 0;
    *tree = { .free = 0, .capacity = 0 };

    sscanf(*ptr, "%d%n", &tree->capacity, &offset);
    tree->capacity += 10;
    *ptr += offset;

    tree->data = (Node*)calloc(tree->capacity, sizeof(Node));

    if (!tree->data) {
        DUMP_ERR(tree, TREE_ALLOC_ERR);
        return TREE_ALLOC_ERR;
    }

    return TREE_OK;
}

void fill_node(Tree* tree, int* child_idx, const char* val) {
    assert(tree);
    assert(val);
    assert(child_idx);

    *child_idx = tree->free;
    tree->data[tree->free].val = val;
    tree->data[tree->free].left_child_idx = -1;
    tree->data[tree->free].right_child_idx = -1;

    tree->free++;
}

//===================== EXIT =========================
void save_node(const Tree* tree, int idx, FILE* file) {
    assert(tree);
    assert(file);

    if (idx == -1) {
        fprintf(file, "(\"nil\")");
        return;
    }

    fprintf(file, "(\"%s\" ", tree->data[idx].val);
    save_node(tree, tree->data[idx].left_child_idx, file);
    fprintf(file, " ");
    save_node(tree, tree->data[idx].right_child_idx, file);
    fprintf(file, ")");
}

void save_exit(Tree* tree, const char* file_name) {
    if (TREE_VERIFY(tree) != TREE_OK)
        return;

    FILE* file = fopen(file_name, "w");
    if (!file) {
        DUMP_ERR(tree, TREE_FILE_ERR);
        return;
    }

    fprintf(file, "%d ", tree->free + 1);

    save_node(tree, tree->root, file);

    fclose(file);
}

void tree_destroy(Tree* tree) {
    for (int i = 0; i < tree->free; i++) {
        free((void*)tree->data[i].val);
    }
    free(tree->data);
}

//================= DUMP TREE ==========================
void dump_node_dot(FILE* file, const Tree* tree, int idx) {
    if (idx == -1) {
        return;
    }

    const Node* node = &tree->data[idx];

    // #ifdef DEBUG
    //     fprintf(file,
    //         "    node_%d [shape=record, label=\"{index = %d | {left = %d | right = %d} | val = %s}\"];\n",
    //         idx,
    //         idx,
    //         node->left_child_idx,
    //         node->right_child_idx,
    //         node->val);
    // #else
    fprintf(file, "    node_%d [label=\"%s\"];\n", idx, node->val);
    // #endif

    if (node->left_child_idx != -1) {
        fprintf(file, "    node_%d -> node_%d [label=\" ДА\", color=\"#44C744\", fontcolor=\"#44C744\"];\n",
            idx, node->left_child_idx);
        dump_node_dot(file, tree, node->left_child_idx);
    }

    if (node->right_child_idx != -1) {
        fprintf(file, "    node_%d -> node_%d [label=\" НЕТ\", color=\"#C828B8\", fontcolor=\"#C828B8\"];\n",
            idx, node->right_child_idx);
        dump_node_dot(file, tree, node->right_child_idx);
    }
}

void show_tree(Tree* tree) {
    if (TREE_VERIFY(tree) != TREE_OK)
        return;

    FILE* file = fopen("graph.dot", "w");
    if (!file) {
        DUMP_ERR(tree, TREE_FILE_ERR);
        return;
    }

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "    rankdir=TB;\n");
    fprintf(file, "    splines=line;\n");
    fprintf(file, "    node [shape=record, style=filled, fillcolor=\"#E6F3FF\", color=\"#4A90E2\", fontcolor=\"#000000\", penwidth=1.5];\n");
    fprintf(file, "    edge [penwidth=1.2];\n\n");

    dump_node_dot(file, tree, tree->root);

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tsvg graph.dot -o graph.svg");
    system("xdg-open graph.svg &");
}
