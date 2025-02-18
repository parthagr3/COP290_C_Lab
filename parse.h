#pragma once

#include "globals.h"
#include "grid.h"

int parse_cell_reference(const char *cell_ref, int *row, int *col);
int parse_range(const char *range, int *start_row, int *start_col, int *end_row, int *end_col);

