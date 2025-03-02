#pragma once

#include "globals.h"
#include "queue.h"
#include "range.h"
#include "set.h"
#include "grid.h"
#include "dependency.h"
#include "formulas.h"

void bfs(int row, int col);
void compute_in_degree(int start_row, int start_col);
void recalculate_with_toposort(int start_row, int start_col);
bool bfs_cycle_check(int start_row, int start_col);