#pragma once

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    bool* data;
    size_t capacity;
    size_t free;
} PathStack;

PathStack stack_initialization(size_t size);
void stack_push(PathStack* st, bool is_yes);
bool stack_pop(PathStack* st);
void stack_destroy(PathStack* st);
