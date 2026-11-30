#include "PathStack.h"
#include <assert.h>
#include <fcntl.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

const char* file_name = "data.txt";

const size_t BUFFER_SIZE = 128;
const size_t SPEECH_BUF_SIZE = 1024;
#define BUF_SIZE "127"

#define DUMP(tree, idx)                                 \
    do {                                                \
        printf("==================================\n"); \
        text_dump(tree, tree.root);                     \
        printf("==================================\n"); \
    } while (0);

void text_dump(Tree tree, int idx) {
    if (idx == -1)
        return;
    printf("node: %s\n", tree.data[idx].val);
    printf("left: %d, right: %d\n", tree.data[idx].left_child_idx, tree.data[idx].right_child_idx);

    text_dump(tree, tree.data[idx].left_child_idx);
    text_dump(tree, tree.data[idx].right_child_idx);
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

int ceil_log2(int x) {
    return (int)ceil(log2(x));
}

void expand_tree(Tree* tree) {
    assert(tree);

    tree->capacity *= 1.5;
    tree->data = (Node*)realloc(tree->data, tree->capacity * sizeof(Node));
    assert(tree->data);
}

const char* open_and_read_from_file(const char* file_name) {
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

void initialization(Tree* tree, const char** ptr) {
    assert(tree);
    assert(ptr);

    int offset = 0;
    *tree = { .free = 0, .capacity = 0 };

    sscanf(*ptr, "%d%n", &tree->capacity, &offset);
    tree->capacity += 10;
    *ptr += offset;

    tree->data = (Node*)calloc(tree->capacity, sizeof(Node));

    assert(tree->data);
}

typedef enum {
    GUESS_OP,
    DEFINITION_OP,
    COMPARE_OP,
    SHOW_OP,
    SAVE_OP,
    NO_SAVE_OP
} UserOp;

UserOp get_state() {
    char input[BUFFER_SIZE] = { };

    while (1) {
        printf("Что вы желаете: [о]тгадать, [д]ать определение,\n[с]равнить объекты, [п]оказать дерево, [в]ыйти с сохранением или [б]ез него?\n");

        scanf(" %" BUF_SIZE "[^\n]", input);

        if (strcmp(input, "о") == 0)
            return GUESS_OP;
        if (strcmp(input, "д") == 0)
            return DEFINITION_OP;
        if (strcmp(input, "с") == 0)
            return COMPARE_OP;
        if (strcmp(input, "п") == 0)
            return SHOW_OP;
        if (strcmp(input, "в") == 0)
            return SAVE_OP;
        if (strcmp(input, "б") == 0)
            return NO_SAVE_OP;

        printf("Попробуй еще раз)\n\n");
    }
}

bool ask_que(const char* que) {
    char input[BUFFER_SIZE] = { };

    while (1) {
        printf("это %s?\n", que);

        scanf(" %" BUF_SIZE "[^\n]", input);

        if (strcmp(input, "да") == 0)
            return true;
        if (strcmp(input, "нет") == 0)
            return false;

        printf("Попробуй еще раз)\n\n");
    }

    return false;
}

void fill_node(Tree* tree, int* child_idx, const char* val){
    assert(tree);
    assert(val);
    assert(child_idx);

    *child_idx = tree->free;
    tree->data[tree->free].val = val;
    tree->data[tree->free].left_child_idx = -1;
    tree->data[tree->free].right_child_idx = -1;

    tree->free++;
}
void add_new_node(Tree* tree, int old_node_idx) {
    assert(tree);

    if (tree->free + 2 >= tree->capacity)
        expand_tree(tree);

    Node* old_node = &tree->data[old_node_idx];

    printf("Кто же это?\n");

    char buffer1[BUFFER_SIZE] = { };
    scanf(" %" BUF_SIZE "[^\n]", buffer1);

    printf("Чем %s отличается от %s?\n", buffer1, old_node->val);
    char buffer2[BUFFER_SIZE] = { };
    scanf(" %" BUF_SIZE "[^\n]", buffer2);

    const char* temp = old_node->val;
    old_node->val = strdup(buffer2);
    assert(old_node->val);

    fill_node(tree, &old_node->left_child_idx, strdup(buffer1));

    fill_node(tree, &old_node->right_child_idx, temp);
}

void guess_word(Tree* tree, int idx) {
    assert(tree);

    bool is_it_yes = ask_que(tree->data[idx].val);
    if (is_it_yes) {
        if (tree->data[idx].left_child_idx == -1) {
            printf("Я же говорил!\n");
        } else {
            guess_word(tree, tree->data[idx].left_child_idx);
        }
    } else {
        if (tree->data[idx].right_child_idx == -1) {
            add_new_node(tree, idx);
        } else {
            guess_word(tree, tree->data[idx].right_child_idx);
        }
    }
}

void dump_node_dot(FILE* file, const Tree* tree, int idx) {
    if (idx == -1) {
        return;
    }

    const Node* node = &tree->data[idx];

    fprintf(file, "    node_%d [label=\"\\\"%s\\\"\"];\n", idx, node->val);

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
    assert(tree);

    FILE* file = fopen("graph.dot", "w");
    assert(file);

    fprintf(file, "digraph Tree {\n");
    fprintf(file, "    rankdir=TB;\n");
    fprintf(file, "    splines=line;\n");
    fprintf(file, "    node [shape=box, style=\"rounded,filled\", fillcolor=\"#E6F3FF\", color=\"#4A90E2\", fontcolor=\"#000000\", penwidth=1.5];\n");
    fprintf(file, "    edge [penwidth=1.2];\n\n");

    dump_node_dot(file, tree, tree->root);

    fprintf(file, "}\n");
    fclose(file);

    system("dot -Tpng graph.dot -o graph.png");
    system("xdg-open graph.png &");
}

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

void save_exit(Tree* tree) {
    assert(tree);

    FILE* file = fopen(file_name, "w");
    assert(file);

    fprintf(file, "%d ", tree->free + 1);

    save_node(tree, tree->root, file);

    fclose(file);
}

bool graph_traversal(Tree* tree, int idx, const char* key, PathStack* st) {
    assert(tree);
    assert(key);
    assert(st);

    if (idx == -1) {
        return false;
    }

    Node* node = &tree->data[idx];

    if (node->left_child_idx == -1 && node->right_child_idx == -1) {
        return strcmp(key, node->val) == 0;
    }

    if (graph_traversal(tree, node->left_child_idx, key, st)) {
        stack_push(st, true);
        return true;
    }

    if (graph_traversal(tree, node->right_child_idx, key, st)) {
        stack_push(st, false);
        return true;
    }

    return false;
}

void definition_word(Tree* tree) {
    assert(tree);

    char input[BUFFER_SIZE] = { };
    printf("Назовите объект: ");
    if (scanf(" %" BUF_SIZE "[^\n]", input) != 1) {
        return;
    }

    PathStack st = stack_initialization((size_t)ceil_log2(tree->free > 1 ? tree->free : 2));

    if (graph_traversal(tree, tree->root, input, &st)) {
        if (st.free == 0) {
            printf("%s — корень/единственный узел без признаков\n", input);
        } else {
            stack_print(tree, tree->root, &st, (int)st.free - 1, 0);
        }
    } else {
        printf("Такого объекта не найдено :(\n");
    }

    stack_destroy(&st);
}

void input_object(char* val) {
    printf("Назовите объект: ");
    scanf(" %" BUF_SIZE "[^\n]", val);

    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

static void append_diff_path(const Tree* tree, int start_node, bool first_dir,
                             PathStack* st, char* buf, size_t buf_size, size_t* pos) {
    int node = start_node;
    bool dir = first_dir;

    while (1) {
        if (*pos >= buf_size) break;

        *pos += (size_t)snprintf(buf + *pos, buf_size - *pos, " %s%s",
                                 dir ? "" : "не ", tree->data[node].val);
        node = dir ? tree->data[node].left_child_idx : tree->data[node].right_child_idx;

        if (st->free == 0) break;
        dir = stack_pop(st);
    }

    if (*pos < buf_size) {
        *pos += (size_t)snprintf(buf + *pos, buf_size - *pos, "\n");
    }
}

void write_compare_stack_inf(Tree* tree, const char* def_1, const char* def_2,
                             PathStack* st_1, PathStack* st_2,
                             char* out_buf, size_t buf_size) {
    assert(tree);
    assert(def_1);
    assert(def_2);
    assert(st_1);
    assert(st_2);
    assert(out_buf);

    size_t pos = 0;
    out_buf[0] = '\0';

    if (strcmp(def_1, def_2) == 0) {
        snprintf(out_buf, buf_size, "Это один и тот же объект: %s\n", def_1);
        return;
    }

    int cur = tree->root;
    bool has_common = false;
    bool dir_1 = false;
    bool dir_2 = false;

    // 1. Общие признаки
    while (st_1->free > 0 && st_2->free > 0) {
        dir_1 = stack_pop(st_1);
        dir_2 = stack_pop(st_2);

        if (dir_1 != dir_2) {
            break;
        }

        if (!has_common) {
            pos += (size_t)snprintf(out_buf + pos, buf_size - pos,
                                    "%s и %s похожи тем, что они", def_1, def_2);
            has_common = true;
        }

        pos += (size_t)snprintf(out_buf + pos, buf_size - pos, " %s%s",
                                dir_1 ? "" : "не ", tree->data[cur].val);
        cur = dir_1 ? tree->data[cur].left_child_idx : tree->data[cur].right_child_idx;
    }

    if (has_common) {
        pos += (size_t)snprintf(out_buf + pos, buf_size - pos, "\n");
    } else {
        pos += (size_t)snprintf(out_buf + pos, buf_size - pos, "Схожеств нет\n");
    }

    // 2. Отличия
    pos += (size_t)snprintf(out_buf + pos, buf_size - pos, "%s", def_1);
    append_diff_path(tree, cur, dir_1, st_1, out_buf, buf_size, &pos);

    pos += (size_t)snprintf(out_buf + pos, buf_size - pos, "%s", def_2);
    append_diff_path(tree, cur, dir_2, st_2, out_buf, buf_size, &pos);
}
void compare_words(Tree* tree) {
    assert(tree);

    char def_1[BUFFER_SIZE] = { };
    char def_2[BUFFER_SIZE] = { };

    size_t cap = (size_t)ceil_log2(tree->free > 1 ? tree->free : 2);
    PathStack st_1 = stack_initialization(cap);
    PathStack st_2 = stack_initialization(cap);

    input_object(def_1);
    input_object(def_2);

    if (!graph_traversal(tree, tree->root, def_1, &st_1)) {
        printf("Ууупс, походу %s нет в моей базе. Попробуй еще раз\n", def_1);
        stack_destroy(&st_1);
        stack_destroy(&st_2);
        return;
    }

    if (!graph_traversal(tree, tree->root, def_2, &st_2)) {
        printf("Ууупс, походу %s нет в моей базе. Попробуй еще раз\n", def_2);
        stack_destroy(&st_1);
        stack_destroy(&st_2);
        return;
    }

    char speech_buf[SPEECH_BUF_SIZE] = { };
    write_compare_stack_inf(tree, def_1, def_2, &st_1, &st_2, speech_buf, sizeof(speech_buf));

    printf("%s", speech_buf);
    // здесь передаёшь speech_buf в синтезатор речи (например, espeak / festival)

    stack_destroy(&st_1);
    stack_destroy(&st_2);
}

void handle_op(Tree* tree, UserOp op) {
    assert(tree);

    switch (op) {
    case GUESS_OP:
        guess_word(tree, tree->root);
        break;
    case SHOW_OP:
        show_tree(tree);
        break;
    case DEFINITION_OP:
        definition_word(tree);
        break;
    case COMPARE_OP:
        compare_words(tree);
        break;
    case SAVE_OP:
        save_exit(tree);
        break;
    case NO_SAVE_OP:
        break;
    default:
        break;
    }
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        file_name = argv[1];
    }

    const char* file_buf = open_and_read_from_file(file_name);
    const char* ptr = file_buf;

    if (!ptr) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    Tree tree = { };
    initialization(&tree, &ptr);

    tree.root = build_tree(&tree, &ptr);

    DUMP(tree, tree.root);

    UserOp op = NO_SAVE_OP;
    do {
        op = get_state();
        handle_op(&tree, op);
    } while (op != NO_SAVE_OP && op != SAVE_OP);

    return 0;
}
