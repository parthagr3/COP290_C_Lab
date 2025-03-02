#include "globals.h"

// ---------------------------- Global Variables Definitions ----------------------------

int REF_ROW = 0;
int REF_COL = 0;
int flag = 0; // can be converted to bool too, kept track for disable_output and enable_output
int prev_flag = 0;

bool invalid = false;
bool unrecognise = false;
bool invalid_range = false;
bool cycle_detected = false;
bool err = false;
float sleep_time = 0;
float var1=0;
int sum1=0;
clock_t start_time;
clock_t end_time;

Cell ***grid = NULL;  // 2D array of pointers (rows and cells)
Cell *allocated_nodes = NULL;

int rows = 100, cols = 100;  // Grid dimensions
int view_row = 0, view_col = 0;  // Current visible window
