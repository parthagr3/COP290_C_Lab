#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "grid.h"
#include "set.h"
#include "queue.h"
#include "bfs_and_toposort.h"
#include "range.h"
#include "parse.h"
#include "dependency.h"
#include "formulas.h"
#include "globals.h"

// *Include your function declarations here*
// void initialize_grid();
// void free_grid();
// void display_grid();
// void set_cell_value(int row, int col, int value);
// void set_cell_formula(int row, int col, const char *formula);
// int evaluate_formula(int row, int col);
// int sum_range(const char *range);
// int avg_range(const char *range);
// bool bfs_cycle_check(int start_row, int start_col);
// void add_dependency(int from_row, int from_col, int to_row, int to_col);
// void remove_old_dependencies(int row, int col);
// bool exists_in_set(SetNode *root, int row, int col);
// SetNode *insert_into_set(SetNode *root, int row, int col);

//----------------------------------

bool handle_command1(const char *command)
{
    invalid = false;
    unrecognise = false;
    invalid_range = false;
    cycle_detected = false;
    err=false;
    char cell_ref[10], value_or_formula[25];
    int row, col;

    // char operation[10], range[14], function[6];
    if (strcmp(command, "disable_output") == 0)
    {
        flag = 1;
        return false;
    }
    else if (strcmp(command, "enable_output") == 0)
    {
        flag = 0;
        prev_flag = 0;
        return false;
    }
    else if (strcmp(command, "w") == 0)
    {
        if (view_row > 0)
        {
            view_row -= VISIBLE_ROWS;
            if (view_row <= 0)
            {
                view_row = 0;
            }
        }
        else
        {
            printf("(Already at the top)\n");
        }
        return false;
    }
    else if (strcmp(command, "s") == 0)
    {
        if (view_row + VISIBLE_ROWS < rows)
        {
            view_row += VISIBLE_ROWS;
            if (view_row + VISIBLE_ROWS >= rows)
            {
                view_row = rows - 10;
            }
        }
        else
        {
            printf("(Already at the bottom)\n");
        }
        return false;
    }
    else if (strcmp(command, "a") == 0)
    {
        if (view_col > 0)
        {
            view_col -= VISIBLE_COLS;
            if (view_col <= 0)
            {
                view_col = 0;
            }
        }
        else
        {
            printf("(Already at the leftmost column)\n");
        }
        return false;
    }
    else if (strcmp(command, "d") == 0)
    {
        if (view_col + VISIBLE_COLS < cols)
        {
            view_col += VISIBLE_COLS;
            if (view_col + VISIBLE_COLS >= cols)
            {
                view_col = cols - 10;
            }
        }
        else
        {
            printf("(Already at the rightmost column)\n");
        }
        return false;
    }
    else if (strncmp(command, "scroll_to ", 10) == 0)
    {
        // printf("%ld",strlen(command+10)); // DEBUG STATEMENT
        if (strlen(command + 10) >= 7)
        {
            return true;
        }

        if (sscanf(command + 10, "%s", cell_ref) == 1)
        {
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                return true;
            }
            if (row >= rows || col >= cols)
            {
                return true;
            }
            view_row = row;

            view_col = col;
        }
        else
        {
            return true;
        }
        return false;
    }
    else if (strchr(command, '=') != NULL)
    {
        char *equal_pos = strchr(command, '='); // Pointer to the position of '='
        char *formula = equal_pos + 1;          // Pointer to the formula part
        if (strlen(formula) >= 21)

        {
            return true;
        }
        if (strlen(command) - strlen(equal_pos) >= 7)
        {
            return true;
        }
        // printf("%ld",strlen(formula));
        // value_or_formula = (char*) malloc((strlen(command) + 1) * sizeof(char)); // Buffer to hold the value or formula
        if (sscanf(command, "%[^=]=%s", cell_ref, value_or_formula) == 2)
        {
            int row, col;
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                return true;
                // printf("Error: Formula too long.\n"); // Debugging
            }
            if (row >= rows || col >= cols)
            {
                return true;
            }
            if (strncmp(value_or_formula, "SLEEP(", 6) == 0 && value_or_formula[strlen(value_or_formula) - 1] == ')')
            {
                char *pos = strchr(value_or_formula, '('); // Pointer to the position of '('
                pos++;
                if (strlen(pos) >= 13)
                {
                    return true;
                }
                char sleep_param[11]; // Buffer to hold the parameter inside SLEEP()
                strncpy(sleep_param, value_or_formula + 6, strlen(value_or_formula) - 7);
                sleep_param[strlen(value_or_formula) - 7] = '\0'; // Null-terminate the extracted value
                bool is_number = true;
                for (int i = 0; sleep_param[i] != '\0'; i++)
                {
                    if (i == 0)
                    {
                        if (!isdigit(sleep_param[i]) && sleep_param[i] != '-')
                        {
                            is_number = false;
                            break;
                        }
                    }
                    else if (!isdigit(sleep_param[i]))
                    {
                        is_number = false;
                        break;
                    }
                }
                if (is_number) // Direct number case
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
                        return true;
                    }
                    if (ref_row > rows || ref_col > cols)
                    {
                        return true;
                    }
                    if (strlen(sleep_param) >= 7)
                    {
                        return true;
                    }
                    for (int i = 0; sleep_param[i] != '\0'; i++)
                    {
                        if (!isupper(sleep_param[i]) && !isdigit(sleep_param[i]))
                        {
                            return true;
                        }
                    }
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            else
            {
                // Step 2: Check if value_or_formula is a pure number
                bool is_number = true;
                if (!isupper(value_or_formula[0]) && !isdigit(value_or_formula[0]) && value_or_formula[0] != '-')
                {
                    return true;
                }
                for (int i = 0; value_or_formula[i] != '\0'; i++)
                {
                    if (i == 0)
                    {
                        if (!isdigit(value_or_formula[i]) && value_or_formula[i] != '-')
                        {
                            is_number = false;
                            break;
                        }
                    }
                    else if (!isdigit(value_or_formula[i]))
                    {
                        is_number = false;
                        break;
                    }
                }
                if (is_number)
                {
                    // It's a pure number → Direct assignment
                    if (strlen(value_or_formula) == 1 && value_or_formula[0] == '-')
                    {
                        return true;
                    }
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
                            return true; // checks for invalid command
                        }
                    }
                    // Step 3: Check if formula is valid
                    int count = 0;
                    bool last_was_operator = true; // Assume first char can be '-' for negatives
                    bool last_char = false;
                    bool last_sign = false;
                    for (int i = 0; value_or_formula[i] != '\0'; i++)
                    {
                        char ch = value_or_formula[i];

                        if (ch == '+' || ch == '*' || ch == '/')
                        {
                            if (i == 0)
                            {
                                return true;
                            }
                            count++;
                            if (count > 1)
                            {
                                return true;
                            }
                            last_was_operator = true; // Mark that last char was an operator
                            last_sign = false;
                            last_char = true;
                        }
                        else if (ch == '-')
                        {
                            // If '-' is the first character or follows another operator, it's part of a negative number
                            if (i == 0 || last_was_operator)
                            {
                                last_was_operator = false; // Next character should be a digit
                                last_sign = true;
                            }
                            else
                            {
                                count++;
                                if (count > 1)
                                {
                                    return true;
                                }
                                if (i == 1 && last_sign == true)
                                {
                                    return true;
                                }
                                last_was_operator = true; // '-' acts as an operator here
                                last_sign = false;
                            }
                            last_char = true;
                        }
                        else
                        {
                            if (!isdigit(ch) && last_sign)
                            {
                                return true;
                            }
                            last_was_operator = false; // Reset flag on encountering a number
                            last_sign = false;
                            last_char = false;
                        }
                    }
                    if (last_char)
                    {
                        return true;
                    }

                    // Step 4: Check if value_or_formula contains an operator (+, -, *, /)
                    if (strpbrk(value_or_formula, "+-*/") == NULL)
                    {
                        // No operator found → Convert to formula by adding "+ 0"
                        strcat(value_or_formula, "+ 0");
                    }
                    // Step 5: Redirect to set_cell_formula
                    // printf("%s",value_or_formula); //DEBUG STATEMENT
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            return false;
        }
        return true; // if none return
    }
    return true; // if none return
}

//----------------------------------------

//-----------------------------------------------------------

//---------------------------------------

bool set_cell_formula1(int row, int col, const char *formula)
{
    // printf("in set cell formula\n"); // DEBUG STATEMENT
    // printf("%s\n",formula); // DEBUG STATEMENT
    // Step 1: Store old formula before modifying it
    char *old_formula;
    // printf("formula in %d,%d before cycle is %s\n",row+1,col+1,grid[row][col]->formula); // DEBUG STATEMENT
    if (grid[row][col]->formula != NULL)
    {
        old_formula = (char *)malloc(25 * sizeof(char));
        strcpy(old_formula, grid[row][col]->formula);
    }
    else
    {
        old_formula = (char *)malloc(sizeof(char));
        old_formula[0] = '\0';
    }
    bool old_is_formula = grid[row][col]->is_formula;

    // Step 2: Remove previous edges and add new
    adding_removing_edge(row, col, formula);
    if (invalid || invalid_range)
    {
        return true;
    }

    // Step 3: Updated the formula too
    grid[row][col]->is_formula = true;
    if (grid[row][col]->formula == NULL)
    {
        grid[row][col]->formula = (char *)malloc(25 * sizeof(char));
    }
    strcpy(grid[row][col]->formula, formula);
    // printf("%s\n",grid[row][col]->formula); // DEBUG STATEMENT

    // Step 4: Detect cycles in the affected subgraph using BFS cycle check
    if (bfs_cycle_check(row, col))
    {
        cycle_detected = true;
        // Revert dependencies if a cycle is found
        adding_removing_edge(row, col, old_formula);
        grid[row][col]->is_formula = old_is_formula;
        free(grid[row][col]->formula);
        if (old_formula[0] == '\0')
        {
            grid[row][col]->formula = NULL;
        }
        else
        {
            grid[row][col]->formula = (char *)malloc(25 * sizeof(char));
            strcpy(grid[row][col]->formula, old_formula); // updated old formula again
        }
        free(old_formula);
        return true;
    }

    // Step 5: Evaluate the formula and check for "ERR"
    if (grid[row][col]->is_error)
    {
        // printf("DEBUG: Marking [%d, %d] as ERR due to evaluation failure.\n", row + 1, col + 1); // DEBUG STATEMENT
    }

    // Step 6: Trigger recalculation if the formula has dependencies
    if (grid[row][col]->adj_count > 0)
    {
        recalculate_with_toposort(row, col);
    }
    else
    {
        grid[row][col]->value = evaluate_formula(row, col);
    }
    free(old_formula);
    return false;
}

void test_set_cell_value()
{
    printf("Running test_set_cell_value...\n");
    set_cell_value(0, 0, 10);
    if (grid[0][0]->value == 10)
    {
        printf("✅ Passed: Set cell value\n");
    }
    else
    {
        printf("❌ Failed: Expected 10, got %d\n", grid[0][0]->value);
    }
}

void test_set_formula()
{
    printf("Running test_set_formula...\n");
    set_cell_formula1(1, 1, "A1+5");
    if (grid[1][1]->is_formula)
    {
        printf("✅ Passed: Set formula\n");
    }
    else
    {
        printf("❌ Failed: Formula not assigned correctly\n");
    }
}

void test_dependency_tracking()
{
    printf("Running test_dependency_tracking...\n");
    set_cell_formula1(2, 2, "B1+C1");
    if (exists_in_set(grid[0][1]->adj_set, 2, 2) && exists_in_set(grid[0][2]->adj_set, 2, 2))
    {
        printf("✅ Passed: Dependency tracking\n");
    }
    else
    {
        printf("❌ Failed: Dependencies not added properly\n");
    }
}

// void test_cycle_detection()
// {
//     printf("Running test_cycle_detection...\n");
//     set_cell_formula1(3, 3, "D4");
//     set_cell_formula1(4, 4, "C3");
//     set_cell_formula1(3, 3, "D4+C3"); // Creates a cycle

//     if (bfs_cycle_check(3, 3))
//     {
//         printf("✅ Passed: Cycle detected successfully\n");
//     }
//     else
//     {
//         printf("❌ Failed: Cycle detection failed\n");
//     }

void test_cycle_detection()
{
    printf("Running test_cycle_detection_complex...\n");
    if (set_cell_formula1(0, 0, "5"))
    {
        printf("❌ Failed: wrong cycle detected ");
    };

    if (set_cell_formula1(1, 0, "A1*2"))
    {
        printf("❌ Failed: wrong cycle detected ");
    };

    if (set_cell_formula1(1, 1, "A1+A2"))
    {
        printf("❌ Failed: wrong cycle detected ");
    };

    if (set_cell_formula1(0, 2, "B2-A3"))
    {
        printf("❌ Failed: wrong cycle detected ");
    }

    if (set_cell_formula1(2, 0, "A1/2"))
    {
        printf("❌ Failed: wrong cycle detected ");
    };

    if (set_cell_formula1(0, 0, "C1+B2"))
    {
        printf("✅ Passed: cycle detected successfully\n");
    }
    else
    {
        printf("❌ Failed: Set cell formula\n");
    };
}

void test_invalid_input_1()
{
    printf("Running invalid input test1...\n");
    if (handle_command1("A2=-C2"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_2()
{
    printf("Running invalid input test2...\n");
    if (handle_command1("SLEEP(ZZZ999 )"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_3()
{
    printf("Running invalid input test3...\n");
    if (handle_command1("A2=5+"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_4()
{
    printf("Running invalid input test4...\n");
    if (handle_command1("EQUAL"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_5()
{
    printf("Running invalid input test5...\n");
    if (handle_command1("A2=((7+8))"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_6()
{
    printf("Running invalid input test6...\n");
    if (handle_command1("A2=STDDEV(ZZZ999:ZZZ9999)"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_7()
{
    printf("Running invalid input test7...\n");
    if (handle_command1("A2=B2---4"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_8()
{
    printf("Running invalid input test8...\n");
    if (handle_command1("A2=+8*C3"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_invalid_input_9()
{
    printf("Running invalid input test9...\n");
    if (set_cell_formula1(2, 2, "MAX(D3:B3)"))
    {
        printf("✅ Passed: invalid input detected\n");
    }
    else
    {
        printf("❌ Failed: invalid input not detected\n");
    }
}

void test_range_queries()
{
    printf("Running test_range_queries...\n");
    set_cell_value(5, 4, 10);
    set_cell_value(5, 5, 20);
    set_cell_value(5, 6, 30);

    int sum_result = sum_range("E6:G6");
    if (sum_result == 60)
    {
        printf("✅ Passed: SUM range query\n");
    }
    else
    {
        printf("❌ Failed: Expected 60, got %d\n", sum_result);
    }
}

void test_avg_query()
{
    printf("Running test_avg_query...\n");
    int avg_result = avg_range("E6:G6");
    if (avg_result == 20)
    {
        printf("✅ Passed: AVG range query\n");
    }
    else
    {
        printf("❌ Failed: Expected 20, got %d\n", avg_result);
    }
}

void test_dependency_removal()
{
    printf("Running test_dependency_removal...\n");

    // Step 1: Set dependencies
    set_cell_formula1(2, 2, "B1+C1");
    if (!(exists_in_set(grid[0][1]->adj_set, 2, 2) && exists_in_set(grid[0][2]->adj_set, 2, 2)))
    {
        printf("❌ Failed: Initial dependencies not set properly\n");
        return;
    }

    // Step 2: Remove formula (should remove dependencies)
    set_cell_value(2, 2, 3); // Clearing formula at C2

    if (!exists_in_set(grid[0][1]->adj_set, 2, 2) && !exists_in_set(grid[0][2]->adj_set, 2, 2))
    {
        printf("✅ Passed: Dependency removal\n");
    }
    else
    {
        printf("❌ Failed: Dependencies not removed properly\n");
    }
}

void test_err_propagation()
{
    printf("Running test_err_propagation...\n");
    handle_command1("K1=MAX(K2:M4)");
    // printf("%d", grid[0][10]->value);
    handle_command1("L2=5");
    // printf("%d", grid[0][10]->value);
    handle_command1("K3=K2/L2");
    handle_command1("L2=0");

    if ((grid[0][10]->is_error && grid[2][10]->is_error))
    {

        printf("✅ Passed: ERR propagation successful\n");
    }
    else
    {

        printf("❌ Failed: ERR propagation failed\n");
    }
}

void sleep_test_2()
{
    printf("Running sleep test2...\n");

    clock_t start = clock();
    handle_command1("A2=SLEEP(-2)");
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    if ((int)time_taken == 0)
    {
        printf("✅ Passed: Sleep function successful\n");
    }
    else
    {
        printf("❌ Failed: Sleep function failed\n");
    }
    if (grid[1][0]->value == -2)
    {
        printf("✅ Passed: Sleep function successful\n");
    }
    else
    {
        printf("❌ Failed: Sleep function failed\n");
    }
}

void sleep_test_3_along_with_err()
{
    printf("Running sleep test3_along_with_err...\n");
    handle_command1("B2=1");
    clock_t start = clock();
    handle_command1("A2=SLEEP(B2)");
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    if ((int)time_taken == 1)
    {
        printf("✅ Passed: Sleep function successful\n");
    }
    else
    {
        printf("❌ Failed: Sleep function failed\n");
    }
    // now do recalculation with formula changing of B2
    handle_command1("D5=0");
    handle_command1("D6=0");
    handle_command1("B2=MAX(D5:D6)");
    handle_command1("D5=D6/0");
    if (grid[1][0]->is_error)
    {
        printf("✅ Passed: Error propagation successful\n");
    }
    else
    {
        printf("❌ Failed: Error propagation failed\n");
    }
}

void sleep_test()
{
    printf("Running sleep test...\n");

    clock_t start = clock();
    handle_command1("A2=SLEEP(2)");
    clock_t end = clock();
    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    // printf("%lf", time_taken);
    if ((int)time_taken == 2)
    {
        printf("✅ Passed: Sleep function successful\n");
    }
    else
    {
        printf("❌ Failed: Sleep function failed\n");
    }
}

void test_stdev()
{
    handle_command1("T10=STDEV(A1:E5)");
    handle_command1("A1=1");
    if (grid[11][21]->value == 0)
    {
        printf("✅ Passed: STDEV function successful\n");
    }
    else
    {
        printf("❌ Failed: STDEV function failed\n");
    }
    handle_command1("A2=2");
    if (grid[11][21]->value == 0)
    {
        printf("✅ Passed: STDEV function successful\n");
    }
    else
    {
        printf("❌ Failed: STDEV function failed\n");
    }
    handle_command1("A3=3");
    if (grid[11][21]->value == 0)
    {
        printf("✅ Passed: STDEV function successful\n");
    }
    else
    {
        printf("❌ Failed: STDEV function failed\n");
    }
}

int main()
{
    printf("=== Running Tests ===\n");
    initialize_grid();

    test_set_cell_value();
    test_set_formula();
    test_dependency_tracking();
    test_cycle_detection();
    test_invalid_input_1();
    test_invalid_input_2();
    test_invalid_input_3();
    test_invalid_input_4();
    test_invalid_input_5();
    test_invalid_input_6();
    test_invalid_input_7();
    test_invalid_input_8();
    test_invalid_input_9();
    test_range_queries();
    test_avg_query();
    test_dependency_removal();
    test_err_propagation();
    sleep_test();
    sleep_test_2();
    sleep_test_3_along_with_err();
    test_stdev();

    free_grid();
    printf("=== All Tests Completed ===\n");
    return 0;
}