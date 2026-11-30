#include "Akinator.h"
#include "PathStack.h"
#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SPEECH_BUF_SIZE 1024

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

int ceil_log2(int x) {
    return (int)ceil(log2(x));
}

void input_object(char* val) {
    printf("Назовите объект: ");
    scanf(" %" BUF_SIZE "[^\n]", val);

    int ch = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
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


char* build_path_string(Tree* tree, int start_idx, PathStack* st, int from_pos, int to_pos) {
    assert(tree);
    assert(st);

    size_t cap = 128;
    size_t len = 0;
    char* buf = (char*)calloc(cap, sizeof(char));
    assert(buf);

    int curr = start_idx;
    bool first = true;

    for (int i = from_pos; i >= to_pos; i--) {
        assert(curr != -1);
        bool is_yes = st->data[i];

        const char* prefix = first ? "" : ", ";
        const char* neg = is_yes ? "" : "не ";
        const char* val = tree->data[curr].val;

        size_t need = strlen(prefix) + strlen(neg) + strlen(val) + 1;
        while (len + need > cap) {
            cap *= 2;
            char* grown = (char*)realloc(buf, cap);
            assert(grown);
            buf = grown;
        }

        len += (size_t)sprintf(buf + len, "%s%s%s", prefix, neg, val);
        first = false;

        curr = is_yes ? tree->data[curr].left_child_idx : tree->data[curr].right_child_idx;
    }

    return buf;
}

void stack_print(Tree* tree, int start_idx, PathStack* st, int from_pos, int to_pos) {
    assert(tree);
    assert(st);

    char* line = build_path_string(tree, start_idx, st, from_pos, to_pos);
    printf("%s\n", line);

    // Здесь же удобно вызвать функцию синтеза речи: speak_text(line);
    free(line);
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
