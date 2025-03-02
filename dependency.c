#include "dependency.h"

void remove_old_dependencies(int row, int col)
{
    if (!grid[row][col] || !grid[row][col]->formula || !grid[row][col]->is_formula)
        return;

    // Allocate memory for formula copy dynamically
    char *formula_copy = (char *)malloc(strlen(grid[row][col]->formula) + 1);
    if (!formula_copy)
    {
        printf("Memory allocation failed for formula copy.\n");
        exit(1);
    }
    strcpy(formula_copy, grid[row][col]->formula);

    char function[10], range[20];

    // Handle Range-Based Functions like MIN, MAX, SUM, etc.
    if ((!(strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')) &&
        sscanf(formula_copy, "%[^()](%[^)])", function, range) == 2)
    {
        int start_row, start_col, end_row, end_col;

        // Check if function is valid
        if (!(strcmp(function, "MIN") == 0 || strcmp(function, "MAX") == 0 ||
              strcmp(function, "SUM") == 0 || strcmp(function, "STDEV") == 0 ||
              strcmp(function, "AVG") == 0))
        {
            free(formula_copy);
            return;
        }

        // Parse range and validate bounds
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            free(formula_copy);
            return;
        }

        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            free(formula_copy);
            return;
        }

        // Remove dependencies from all range cells
        for (int i = start_row; i <= end_row; i++)
        {
            for (int j = start_col; j <= end_col; j++)
            {
                if (grid[i][j])
                {
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", i + 1, j + 1, row + 1, col + 1);
                    grid[i][j]->adj_set = remove_node(grid[i][j]->adj_set, row, col);
                    grid[i][j]->adj_count--;
                }
                if (grid[i][j]->adj_count == 0)
                {
                    free_set(grid[i][j]->adj_set);
                    grid[i][j]->adj_set = NULL;
                }
            }
        }
    }
    // Handle `SLEEP()` Function
    else if (strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')
    {
        char sleep_param[10];
        strncpy(sleep_param, formula_copy + 6, strlen(formula_copy) - 7);
        sleep_param[strlen(formula_copy) - 7] = '\0';

        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col) || ref_row >= rows || ref_col >= cols)
        {
            free(formula_copy);
            return;
        }

        if (grid[ref_row][ref_col])
        {
            // printf("DEBUG: Removing edge [%d, %d] → [%d, %d] (SLEEP case)\n", ref_row + 1, ref_col + 1, row + 1, col + 1);
            grid[ref_row][ref_col]->adj_set = remove_node(grid[ref_row][ref_col]->adj_set, row, col);
            grid[ref_row][ref_col]->adj_count--;
        }
        if (grid[ref_row][ref_col]->adj_count == 0)
        {
                free_set(grid[ref_row][ref_col]->adj_set);
                grid[ref_row][ref_col]->adj_set = NULL;
        }
    }
    // Handle Standard Formulas (e.g., A1+B2*C3)
    else
    {
        char *token = strtok(formula_copy, "+-*/");
        while (token)
        {
            int parent_row, parent_col;
            if (parse_cell_reference(token, &parent_row, &parent_col))
            {
                if (grid[parent_row][parent_col])
                {
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", parent_row + 1, parent_col + 1, row + 1, col + 1);
                    grid[parent_row][parent_col]->adj_set = remove_node(grid[parent_row][parent_col]->adj_set, row, col);
                    grid[parent_row][parent_col]->adj_count--;
                }
                if (grid[parent_row][parent_col]->adj_count == 0)
                {
                        free_set(grid[parent_row][parent_col]->adj_set);
                        grid[parent_row][parent_col]->adj_set = NULL;
                }
            }
            token = strtok(NULL, "+-*/");
        }
    }
    // Free dynamically allocated memory
    free(formula_copy);
}



void add_dependency(int from_row, int from_col, int to_row, int to_col)
{
    Cell *from_cell = grid[from_row][from_col];

    if (!find(from_cell->adj_set, to_row, to_col))  // Avoid duplicates
    {
        from_cell->adj_set = insert_into_set(from_cell->adj_set, to_row, to_col);
        from_cell->adj_count++;
        // printf("DEBUG: Added Edge from (%d,%d) to (%d,%d)\n",from_row+1,from_col+1,to_row+1,to_col+1);
    }
    
}


void update_dependencies(int row, int col, const char *formula)
{
    if (grid[row][col] == NULL)
        return;
    if (formula==NULL)
        {
            return;
        }
    // Step 1: Remove old dependencies
    if (grid[row][col]->is_formula)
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
            add_dependency(ref_row, ref_col, row, col);         // Adds to adj_list
        }
        token = strtok(NULL, "+-*/");
    }
}