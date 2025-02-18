#pragma once

#include "globals.h"
#include "grid.h"
#include "parse.h"
#include "formulas.h"

void compute_range_values(int start_row, int start_col, int end_row, int end_col,
    long int *min_value, long int *max_value, int *sum, int *count);
int min_range(const char *range);
int max_range(const char *range);
int sum_range(const char *range);
int avg_range(const char *range);
int stddev_range(const char *range);