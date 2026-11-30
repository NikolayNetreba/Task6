#include "PathStack.h"

PathStack stack_initialization(size_t size) {
    assert(size > 0);

    PathStack st = {
        .data = (bool*)calloc(size, sizeof(bool)),
        .capacity = size,
        .free = 0
    };
    assert(st.data);

    return st;
}

static void expand_stack(PathStack* st) {
    assert(st);

    st->capacity *= 2;
    bool* new_data = (bool*)realloc(st->data, st->capacity * sizeof(bool));
    assert(new_data);
    st->data = new_data;
}

void stack_push(PathStack* st, bool is_yes) {
    assert(st);

    if (st->capacity == st->free) {
        expand_stack(st);
    }

    st->data[st->free] = is_yes;
    st->free++;
}

bool stack_pop(PathStack* st){
    assert(st);
    assert(st->free > 0);

    st->free--;
    bool res = st->data[st->free];
    st->data[st->free] = 0;

    return res;
}

void stack_destroy(PathStack* st) {
    assert(st);

    free(st->data);
    st->data = NULL;
    st->free = 0;
    st->capacity = 0;
}
