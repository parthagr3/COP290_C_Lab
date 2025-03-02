#pragma once

#include "globals.h"

SetNode *create_node(int row, int col);
int get_height(SetNode *node);
int get_balance(SetNode *node);
SetNode *right_rotate(SetNode *y);
SetNode *left_rotate(SetNode *x);
SetNode *insert_into_set(SetNode *root, int row, int col);
SetNode *find(SetNode *root, int row, int col);
SetNode *remove_node(SetNode *root, int row, int col);
void free_set(SetNode *root);
SetNode *find_min(SetNode *root);
int exists_in_set(SetNode *root, int row, int col);