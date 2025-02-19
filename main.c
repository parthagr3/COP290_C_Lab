#include "globals.h"
#include "bfs_and_toposort.h"
#include "queue.h"
#include "range.h"
#include "grid.h"
#include "formulas.h"
#include "dependency.h"


void handle_command(const char *command)
{
    char cell_ref[10], value_or_formula[100];
    int row, col;
    char operation[10], range[20], function[10];
    if (strcmp(command, "disable_output") == 0)
    {
        flag = 1;
        return;
    }
    else if (strcmp(command, "enable_output") == 0)
    {
        flag = 0;
        prev_flag = 1;
        return;
    }
    else if (strcmp(command, "w") == 0)
    {
        if (view_row > 0)
        {
            view_row -= VISIBLE_ROWS;
        }
        else
        {
            printf("(Already at the top)\n");
        }
        return;
    }
    else if (strcmp(command, "s") == 0)
    {
        if (view_row + VISIBLE_ROWS < rows)
        {
            view_row += VISIBLE_ROWS;
            for (int i = view_row; i < view_row + VISIBLE_ROWS && i < rows; i++)
            {
                allocate_row(i);
            }
        }
        else
        {
            printf("(Already at the bottom)\n");
        }
        return;
    }
    else if (strcmp(command, "a") == 0)
    {
        if (view_col > 0)
        {
            view_col -= VISIBLE_COLS;
        }
        else
        {
            printf("(Already at the leftmost column)\n");
        }
        return;
    }
    else if (strcmp(command, "d") == 0)
    {
        if (view_col + VISIBLE_COLS < cols)
        {
            view_col += VISIBLE_COLS;
            for (int i = view_col; i < view_col + VISIBLE_COLS && i < cols; i++)
            {
                allocate_col(i);
            }
        }
        else
        {
            printf("(Already at the rightmost column)\n");
        }
        return;
    }
    else if (strncmp(command, "scroll_to ", 10) == 0)
    {
        if (sscanf(command + 10, "%s", cell_ref) == 1)
        {
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (row >= rows || col >= cols)
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            view_row = row;
            view_col = col;
            if (view_row < rows)
            {
                for (int i = view_row; i < view_row + VISIBLE_ROWS && i < rows; i++)
                {
                    allocate_row(i);
                }
            }
            else
            {
                printf("(Already at the bottom)\n");
            }
            if (view_col < cols)
            {
                for (int i = view_col; i < view_col + VISIBLE_COLS && i < cols; i++)
                {
                    allocate_col(i);
                }
            }
            else
            {
                printf("(Already at the rightmost column)\n");
            }
        }
        else
        {
            invalid = 1;
        }
        return;
    }
    else if (strchr(command, '=') != NULL)
    {
        if (sscanf(command, "%[^=]=%s", cell_ref, value_or_formula) == 2)
        {
            int row, col;
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (row >= rows || col >= cols)
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (strncmp(value_or_formula, "SLEEP(", 6) == 0 && value_or_formula[strlen(value_or_formula) - 1] == ')')
            {
                char sleep_param[20]; // Buffer to hold the parameter inside SLEEP()
                strncpy(sleep_param, value_or_formula + 6, strlen(value_or_formula) - 7);
                sleep_param[strlen(value_or_formula) - 7] = '\0';     // Null-terminate the extracted value
                if (isdigit(sleep_param[0]) || sleep_param[0] == '-') // Direct number case
                {
                    int halt = atoi(sleep_param);
                    clock_t temp = clock();
                    while (1)
                    {
                        clock_t temp2 = clock();
                        if ((int)(temp2 - temp) / CLOCKS_PER_SEC >= halt)
                        {
                            break;
                        }
                    }
                    set_cell_value(row, col, atoi(sleep_param));
                }
                else // Cell reference case (e.g., SLEEP(B1))
                {
                    int ref_row, ref_col;
                    if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
                    {
                        end_time = clock();
                        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                        invalid = 1;
                        return;
                    }
                    if (ref_row > rows || ref_col > cols)
                    {
                        end_time = clock();
                        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                        invalid = 1;
                        return;
                    }
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            else
            {
                // Step 2: Check if value_or_formula is a pure number
                int is_number = 1;
                for (int i = 0; value_or_formula[i] != '\0'; i++)
                {
                    if (!isdigit(value_or_formula[i]) && value_or_formula[i] != '-')
                    {
                        is_number = 0;
                        break;
                    }
                }

                if (is_number)
                {
                    // It's a pure number → Direct assignment
                    set_cell_value(row, col, atoi(value_or_formula));
                }
                else
                {
                    for (int i = 0; value_or_formula[i] != '\0'; i++)
                    {
                        if (!isupper(value_or_formula[i]) && !isdigit(value_or_formula[i]) &&
                            value_or_formula[i] != '+' && value_or_formula[i] != '-' &&
                            value_or_formula[i] != '*' && value_or_formula[i] != '/' && value_or_formula[i] != '(' && value_or_formula[i] != ')' && value_or_formula[i] != ':')
                        {
                            invalid = 1;
                            return;
                        }
                    }
                    // Step 3: Check if value_or_formula contains an operator (+, -, *, /)
                    if (strpbrk(value_or_formula, "+-*/") == NULL)
                    {
                        // No operator found → Convert to formula by adding "+ 0"
                        strcat(value_or_formula, " + 0");
                    }

                    // Step 4: Redirect to set_cell_formula
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            return;
        }
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid = 1;
        return;
    }
    end_time = clock();
    sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
    unrecognise = 1;
    return;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <rows> <columns>\n", argv[0]);
        return 1;
    }

    rows = atoi(argv[1]);
    cols = atoi(argv[2]);

    if (rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS)
    {
        printf("Invalid grid size. Rows must be 1-%d and columns 1-%d.\n", MAX_ROWS, MAX_COLS);
        return 1;
    }

    initialize_grid();

    char command[256];
    while (1)
    {
        if (!flag)
        {
            if (!prev_flag)
            {
                display_grid();
            }
            else
            {
                prev_flag = 0;
            }
        }
        if (!invalid && !unrecognise && !invalid_range && !cycle_detected)
        {
            printf("[%.1f] (ok) > ", sleep_time); // Placeholder for execution time
        }
        else if (invalid_range)
        {
            printf("[%.1f] (Invalid Range) > ", sleep_time);
        }
        else if (invalid)
        {
            printf("[%.1f] (Invalid Command) > ", sleep_time);
        }
        else if (unrecognise)
        {
            printf("[%.1f] (Unrecognised cmd) > ", sleep_time);
        }
        else if (cycle_detected)
        {
            printf("[%.1f] (Cycle Detected) > ", sleep_time);
        }
        invalid = 0;
        unrecognise = 0;
        invalid_range = 0;
        cycle_detected = 0;
        if (!fgets(command, sizeof(command), stdin))
        {
            break;
        }

        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline
        if (strcmp(command, "q") == 0)
        {
            break;
        }
        start_time = clock();
        handle_command(command);
        end_time = clock();

        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
    }

    free_grid();
    return 0;
}