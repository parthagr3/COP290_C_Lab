#pragma once

#include "globals.h"

void initialize_grid();
void display_grid();
void get_column_label(int col, char *label);
void free_grid();
void allocate_row(int row);
void allocate_col(int col);