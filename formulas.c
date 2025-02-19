#include "globals.h"
#include "grid.h"
#include "formulas.h"
#include "dependency.h"
#include "parse.h"
#include "range.h"
#include "bfs_and_toposort.h"

void set_cell_value(int row, int col, int value)
{
    // printf("in set_value\n"); // DEBUG STATEMENT
    allocate_row(row);
    allocate_col(col);

    if (grid[row][col] == NULL)
    {
        grid[row][col] = calloc(1, sizeof(Cell));
    }

    // If the cell previously had a formula, remove dependencies
    if (grid[row][col]->is_formula)
    {
        remove_old_dependencies(row, col);
        grid[row][col]->is_formula = 0;
    }

    // Assign the new value
    grid[row][col]->value = value;
    grid[row][col]->is_error = 0;
    // printf("%d\n", grid[row][col]->adj_count); // DEBUG STATEMENT
    if (grid[row][col]->adj_count > 0)
    {
        recalculate_with_toposort(row, col);
    }
    // Trigger recalculation for dependent cells
}

void set_cell_formula(int row, int col, const char *formula)
{
    // printf("in set cell formula\n"); // DEBUG STATEMENT
    allocate_row(row);
    allocate_col(col);

    if (grid[row][col] == NULL)
    {
        grid[row][col] = calloc(1, sizeof(Cell));
    }
    grid[row][col]->is_error = 0;
    // Step 1: Store old formula before modifying it
    char old_formula[100];
    strncpy(old_formula, grid[row][col]->formula, sizeof(old_formula) - 1);
    old_formula[sizeof(old_formula) - 1] = '\0';

    char function[10], range[20];
    int old_is_formula = grid[row][col]->is_formula;

    // Step 2: Handle range queries (MIN, MAX, SUM, AVG)
    if ((!(strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')')) &&
        sscanf(formula, "%[^()](%[^)])", function, range) == 2)
    {
        int start_row, start_col, end_row, end_col;
        if (!(strcmp(function, "MIN") == 0 || strcmp(function, "MAX") == 0 ||
              strcmp(function, "SUM") == 0 || strcmp(function, "STDEV") == 0 ||
              strcmp(function, "AVG") == 0))
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return;
        }
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return;
        }
        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return;
        }
        if (strncmp)
            // Remove old dependencies before adding new ones
            remove_old_dependencies(row, col);

        // Add edges from all range cells to the given cell
        for (int i = start_row; i <= end_row; i++)
        {
            for (int j = start_col; j <= end_col; j++)

            {
                allocate_row(i);
                allocate_col(j);
                if (grid[i][j] == NULL)
                {
                    grid[i][j] = calloc(1, sizeof(Cell));
                }
                add_dependency(i, j, row, col);
                add_reverse_dependency(row, col, i, j);
            }
        }
    }
    else if (strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')')
    {
        char sleep_param[20];
        strncpy(sleep_param, formula + 6, strlen(formula) - 7);
        sleep_param[strlen(formula) - 7] = '\0';

        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return;
        }
        if (ref_row >= rows || ref_col >= cols)
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return;
        }
        allocate_row(ref_row);
        allocate_col(ref_col);
        if (grid[ref_row][ref_col] == NULL)
        {
            grid[ref_row][ref_col] = calloc(1, sizeof(Cell));
        }
        remove_old_dependencies(row, col);
        add_dependency(ref_row, ref_col, row, col);
    }
    else
    {

        update_dependencies(row, col, formula);
    }

    grid[row][col]->is_formula = 1;

    // Step 3: Identify affected subgraph using BFS
    // printf("in\n");
    // clock_t start_time = clock();
    // // bfs(row, col);
    // clock_t end_time = clock();
    // printf("time taken for bfs %f\n", (float)(end_time - start_time) / CLOCKS_PER_SEC); // DEBUG STATEMENT

    // Step 4: Detect cycles in the affected subgraph using BFS cycle check
    if (bfs_cycle_check(row, col))
    {
        cycle_detected = 1;
        // Revert dependencies if a cycle is found
        update_dependencies(row, col, old_formula);
        grid[row][col]->is_formula = old_is_formula;
        return;
    }

    // Step 5: Store new formula only after confirming no cycle
    strncpy(grid[row][col]->formula, formula, sizeof(grid[row][col]->formula) - 1);
    grid[row][col]->formula[sizeof(grid[row][col]->formula) - 1] = '\0';
    grid[row][col]->is_formula = 1;

    // Step 6: Evaluate the formula and check for "ERR"
    grid[row][col]->value = evaluate_formula(row, col);
    if (grid[row][col]->is_error)
    {
        printf("DEBUG: Marking [%d, %d] as ERR due to evaluation failure.\n", row + 1, col + 1); // DEBUG STATEMENT
    }
    int has_error = 0;
        if (grid[row][col] && grid[row][col]->rev_adj_count > 0)
        {
            for (int k = 0; k < grid[row][col]->rev_adj_count; k++)
            {
                int parent_row = grid[row][col]->rev_adj_list[k][0];
                int parent_col = grid[row][col]->rev_adj_list[k][1];

                if (grid[parent_row][parent_col] && grid[parent_row][parent_col]->is_error)
                {
                    has_error = 1;
                    break;
                }
            }
        }

        // Step 6: Update value or mark as "ERR"
        if (has_error)
        {
            // printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1); // DEBUG STATEMENT
            grid[row][col]->is_error = 1;
        }

    // Step 7: Trigger recalculation if the formula has dependencies
    if (grid[row][col]->adj_count > 0)
    {
        recalculate_with_toposort(row, col);
    }
}

int evaluate_formula(int row, int col)
{
    if (grid[row][col] == NULL || !grid[row][col]->is_formula)
    {
        return (grid[row][col] != NULL) ? grid[row][col]->value : 0; // Return direct value
    }

    char formula_copy[100];
    strncpy(formula_copy, grid[row][col]->formula, sizeof(formula_copy) - 1);
    formula_copy[sizeof(formula_copy) - 1] = '\0'; // Ensure null-termination

    char function[10], range[20];

    if ((!(strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')) && sscanf(formula_copy, "%[^()](%[^)])", function, range) == 2)
    {
        int start_row, start_col, end_row, end_col;
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return 0;
        }
        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return 0;
        }
        if (strcmp(function, "MIN") == 0)
        {
            return min_range(range);
        }
        else if (strcmp(function, "MAX") == 0)
        {
            return max_range(range);
        }
        else if (strcmp(function, "SUM") == 0)
        {
            return sum_range(range);
        }
        else if (strcmp(function, "AVG") == 0)
        {
            return avg_range(range);
        }
        else if (strcmp(function, "STDEV") == 0)
        {
            return stddev_range(range);
        }
        else
        {
            invalid = 1;
            return 0;
        }
    }
    else if (strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')
    {
        char sleep_param[20]; // Buffer to hold the parameter inside SLEEP()
        strncpy(sleep_param, formula_copy + 6, strlen(formula_copy) - 7);
        sleep_param[strlen(formula_copy) - 7] = '\0'; // Null-terminate the extracted value
        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return 0;
        }
        if (ref_row >= rows || ref_col >= cols)
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return 0;
        }
        if (grid[ref_row][ref_col]->is_error == 1)
        {
            grid[row][col]->is_error = 1;
            return 0;
        }
        int halt = 0;
        halt = (grid[ref_row][ref_col] != NULL) ? grid[ref_row][ref_col]->value : 0;
        clock_t temp = clock();
        while (1)
        {
            clock_t temp2 = clock();
            if ((int)(temp2 - temp) / CLOCKS_PER_SEC >= halt)
            {
                break;
            }
        }
        return halt;
    }
    // clock_t temp = clock();
    int result = 0, value = 0;
    char last_operator = '+'; // Default to addition if no operator found
    char *ptr = formula_copy;
    while (*ptr)
    {
        while (*ptr == ' ')
            ptr++; // Skip whitespace

        if (isalpha(*ptr))
        {
            char ref[10];
            int ref_row, ref_col, i = 0;

            while (isalpha(*ptr) || isdigit(*ptr))
            {
                ref[i++] = *ptr++;
            }
            ref[i] = '\0';
            if (!(parse_cell_reference(ref, &ref_row, &ref_col)))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return 0;
            }
            else
            {
                if (ref_row >= rows || ref_col >= cols)
                {
                    end_time = clock();
                    sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                    invalid = 1;
                    return 0;
                }
                if (grid[ref_row][ref_col] && grid[ref_row][ref_col]->is_error)
                {
                    grid[row][col]->is_error = 1;
                    return 0;
                }
                else if (grid[ref_row][ref_col])
                {
                    if (grid[ref_row][ref_col] != NULL)
                        value = grid[ref_row][ref_col]->value;
                }
                else
                {
                    value = 0;
                }
            }
        }
        else if (isdigit(*ptr) || (*ptr == '-' && isdigit(*(ptr + 1))))
        {
            value = strtol(ptr, &ptr, 10);
        }

        if (last_operator == '+')
            result += value;
        else if (last_operator == '-')
            result -= value;
        else if (last_operator == '*')
            result *= value;
        else if (last_operator == '/')
        {
            if (value == 0)
            {
                // printf("ERROR: Division by zero at [%d, %d].\n", row + 1, col + 1); // DEBUG STATEMENT
                grid[row][col]->is_error = 1;
                return 0;
            }
            else
            {
                result /= value;
            }
        }
        grid[row][col]->is_error = 0;

        while (*ptr == ' ')
            ptr++; // Skip whitespace

        if (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/')
        {
            last_operator = *ptr;
            ptr++;
        }
    }
    // clock_t temp2 = clock();
    // printf("time taken for evaluating formula %f\n", (float)(temp2 - temp) / CLOCKS_PER_SEC);

    return result;
}