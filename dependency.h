#ifndef DEPENDENCY_H
#define DEPENDENCY_H   

#include "grid.h"
#include "globals.h"
#include "parse.h"
#include "set.h"
#include "queue.h"

void remove_old_dependencies(int row, int col);
void add_dependency(int from_row, int from_col, int to_row, int to_col);
void update_dependencies(int row, int col, const char *formula);

#endif // DEPENDENCY_H