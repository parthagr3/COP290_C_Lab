#pragma once

#ifndef GLOBALS_H
#define GLOBALS_H
#define MAX_ROWS 999
#define MAX_COL_HEADER_LEN 4 // Maximum length for "ZZZ"
#define MAX_COLS 18278
#define VISIBLE_ROWS 10
#define VISIBLE_COLS 10

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // For toupper, isdigit, isalpha
#include <limits.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>

// ---------------------------- Queue Structure ----------------------------

typedef struct {
    int **data;   // 2D array to store (row, col) pairs
    int size;     // Number of elements in the queue
    int front;    // Index of the front element
    int rear;     // Index of the rear element
    int capacity; // Maximum capacity of the queue
} ArrayQueue;

//-----------------------------self-balancing bst---------------------------

// Define a node for the AVL tree-based set
typedef struct SetNode
{
    struct SetNode *left, *right;
    int row, col;
    int height;
} SetNode;

// ---------------------------- Cell Structure ----------------------------

typedef struct
{
    SetNode *adj_set;  // Replaces adj_list
    char* formula;
    int value;
    int in_degree;
    int sum; // Needed for Topological Sort
    float var;
    int adj_count;
    bool is_formula;
    bool is_error;
} Cell;

// ---------------------------- Global Variables ----------------------------

extern int REF_ROW;
extern int REF_COL;
extern int flag;
extern int prev_flag;

extern bool invalid;
extern bool unrecognise;
extern bool invalid_range;
extern bool cycle_detected;
extern float sleep_time;
extern bool err;
extern int sum1;
extern float var1;
extern clock_t start_time;
extern clock_t end_time;

extern Cell ***grid;  // 2D array of pointers (rows and cells)
extern Cell *allocated_nodes;
extern int rows, cols;  // Grid dimensions
extern int view_row, view_col;  // Current visible window

#endif
