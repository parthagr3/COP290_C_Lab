#pragma once

#include "globals.h"
#include "grid.h"
#include "dependency.h"
#include "parse.h"
#include "range.h"
#include "bfs_and_toposort.h"

void set_cell_value(int row, int col, int value);
void set_cell_formula(int row, int col, const char *formula);
int evaluate_formula(int row, int col);
void adding_removing_edge(int row,int col,const char *formula);
