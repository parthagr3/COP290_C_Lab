#include "globals.h"

// ---------------------------- Global Variables Definitions ----------------------------

int REF_ROW = 0;
int REF_COL = 0;
int flag = 0;
int prev_flag = 0;
int invalid = 0;
int unrecognise = 0;
int invalid_range = 0;
int cycle_detected = 0;
float sleep_time = 0;

clock_t start_time;
clock_t end_time;

Cell ***grid = NULL;  // 2D array of pointers (rows and cells)
int rows = 0, cols = 0;  // Grid dimensions
int view_row = 0, view_col = 0;  // Current visible window
int max_row_allocated = 0, max_col_allocated = 0;  // Max allocated rows & columns
