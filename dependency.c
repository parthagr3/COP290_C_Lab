#include "globals.h"
#include "dependency.h"
#include "grid.h"
#include "parse.h"

void remove_old_dependencies(int row, int col)
{
    if (grid[row][col] == NULL)
        return;

    // Step 1: Loop through parents and remove this cell from their adj_list
    for (int i = 0; i < grid[row][col]->rev_adj_count; i++)
    {
        int parent_row = grid[row][col]->rev_adj_list[i][0];
        int parent_col = grid[row][col]->rev_adj_list[i][1];

        if (grid[parent_row][parent_col] != NULL)
        {
            // Remove (parent_row, parent_col) → (row, col) dependency
            // printf("DEBUG: Removing edge from [%d, %d] → [%d, %d]\n", parent_row + 1, parent_col + 1, row + 1, col + 1); // DEBUG STATEMENT
            Cell *parent = grid[parent_row][parent_col];

            int new_count = 0;
            for (int j = 0; j < parent->adj_count; j++)
            {
                if (parent->adj_list[j][0] != row || parent->adj_list[j][1] != col)
                {
                    parent->adj_list[new_count][0] = parent->adj_list[j][0];
                    parent->adj_list[new_count][1] = parent->adj_list[j][1];
                    new_count++;
                }
            }
            parent->adj_count = new_count;
        }
    }

    // Step 2: Clear reverse adjacency list for this cell
    free(grid[row][col]->rev_adj_list);
    grid[row][col]->rev_adj_list = NULL;
    grid[row][col]->rev_adj_count = 0;
}

void add_dependency(int from_row, int from_col, int to_row, int to_col)
{
    allocate_row(from_row);
    allocate_col(from_col);

    Cell *from_cell = grid[from_row][from_col];

    // Expand adjacency list
    from_cell->adj_list = realloc(from_cell->adj_list, (from_cell->adj_count + 1) * sizeof(int *));
    from_cell->adj_list[from_cell->adj_count] = calloc(2, sizeof(int));
    from_cell->adj_list[from_cell->adj_count][0] = to_row;
    from_cell->adj_list[from_cell->adj_count][1] = to_col;
    from_cell->adj_count++;

    // printf("DEBUG: Added edge from [%d, %d] → [%d, %d]\n", from_row + 1, from_col + 1, to_row + 1, to_col + 1);
}

void add_reverse_dependency(int child_row, int child_col, int parent_row, int parent_col)
{
    allocate_row(child_row);
    allocate_col(child_col);

    Cell *child_cell = grid[child_row][child_col];

    // Expand reverse adjacency list
    child_cell->rev_adj_list = realloc(child_cell->rev_adj_list, (child_cell->rev_adj_count + 1) * sizeof(int *));
    child_cell->rev_adj_list[child_cell->rev_adj_count] = calloc(2, sizeof(int));
    child_cell->rev_adj_list[child_cell->rev_adj_count][0] = parent_row;
    child_cell->rev_adj_list[child_cell->rev_adj_count][1] = parent_col;
    child_cell->rev_adj_count++;
}

void update_dependencies(int row, int col, const char *formula)
{
    if (grid[row][col] == NULL)
        return;

    // Step 1: Remove old dependencies
    if (grid[row][col]->is_formula == 1)
    {
        remove_old_dependencies(row, col);
    }

    // Step 2: Parse new formula and add new dependencies
    char ref[10];
    int ref_row, ref_col;

    // Make a writable copy of formula
    char formula_copy[strlen(formula) + 1];
    strcpy(formula_copy, formula);

    char *token = strtok(formula_copy, "+-*/");
    while (token != NULL)
    {
        if (parse_cell_reference(token, &ref_row, &ref_col))
        {
            allocate_row(ref_row);
            allocate_col(ref_col);
            if (grid[ref_row][ref_col] == NULL)
            {
                grid[ref_row][ref_col] = calloc(1, sizeof(Cell));
            }
            add_dependency(ref_row, ref_col, row, col);         // Adds to adj_list
            add_reverse_dependency(row, col, ref_row, ref_col); // Adds to rev_adj_list
        }
        token = strtok(NULL, "+-*/");
    }
}