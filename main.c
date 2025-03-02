#include "globals.h"
#include "grid.h"
#include "formulas.h"
#include "parse.h"

void handle_command(const char *command)
{
    char cell_ref[10], value_or_formula[25];
    int row, col;
    // char operation[10], range[14], function[6];
    if (strcmp(command, "disable_output") == 0)
    {
        flag = 1;
        return;
    }
    else if (strcmp(command, "enable_output") == 0)
    {
        flag = 0;
        prev_flag = 0;
        return;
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
        return;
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
        return;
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
        return;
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
        return;
    }
    else if (strncmp(command, "scroll_to ", 10) == 0)
    {
        // printf("%ld",strlen(command+10)); // DEBUG STATEMENT
        if(strlen(command+10)>=7)
        {
            invalid = true;
            return;
        }
       
        if (sscanf(command + 10, "%s", cell_ref) == 1)
        {
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                invalid = true;
                return;
            }
            if (row >= rows || col >= cols)
            {
                invalid = true;
                return;
            }
            view_row = row;
            
            view_col = col;
            
        }
        else
        {
            invalid = true;
        }
        return;
    }
    else if (strchr(command, '=') != NULL)
    {
        char *equal_pos = strchr(command, '='); // Pointer to the position of '='
        char *formula = equal_pos + 1;          // Pointer to the formula part
        if (strlen(formula) >= 21)
        
        {
            invalid = true;
            return;
        }
        if(strlen(command)-strlen(equal_pos)>=7)
        {
            invalid = true;
            return;
        }
        // printf("%ld",strlen(formula));
        // value_or_formula = (char*) malloc((strlen(command) + 1) * sizeof(char)); // Buffer to hold the value or formula
        if (sscanf(command, "%[^=]=%s", cell_ref, value_or_formula) == 2)
        {
            int row, col;
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                invalid = true;
                // printf("Error: Formula too long.\n"); // Debugging
                return;
            }
            if (row >= rows || col >= cols)
            {
                invalid = true;
                return;
            }
            if (strncmp(value_or_formula, "SLEEP(", 6) == 0 && value_or_formula[strlen(value_or_formula) - 1] == ')')
            {
                char* pos = strchr(value_or_formula, '('); // Pointer to the position of '('
                pos++;
                if(strlen(pos)>=13)
                {
                    invalid= true;
                    return;
                }
                char sleep_param[11]; // Buffer to hold the parameter inside SLEEP()
                strncpy(sleep_param, value_or_formula + 6, strlen(value_or_formula) - 7);
                sleep_param[strlen(value_or_formula) - 7] = '\0';     // Null-terminate the extracted value
                bool is_number = true;
                for (int i = 0; sleep_param[i] != '\0'; i++)
                {
                    if (i==0)
                    {
                        if(!isdigit(sleep_param[i]) && sleep_param[i] != '-')
                        {
                            is_number = false;
                            break;
                        }
                    }
                    else if(!isdigit(sleep_param[i]))
                    {
                        is_number=false;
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
                        invalid = true;
                        return;
                    }
                    if (ref_row > rows || ref_col > cols)
                    {
                        invalid = true;
                        return;
                    }
                    if(strlen(sleep_param)>=7)
                    {
                        invalid=true;
                        return;
                    }
                    for(int i=0;sleep_param[i]!='\0';i++)
                    {
                        if(!isupper(sleep_param[i]) && !isdigit(sleep_param[i]))
                        {
                            invalid=true;
                            return;
                        }
                    }
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            else
            {
                // Step 2: Check if value_or_formula is a pure number
                bool is_number = true;
                if(!isupper(value_or_formula[0]) && !isdigit(value_or_formula[0]) && value_or_formula[0]!='-')
                {
                    invalid=true;
                    return;
                }
                for (int i = 0; value_or_formula[i] != '\0'; i++)
                {
                    if (i==0)
                    {
                        if(!isdigit(value_or_formula[i]) && value_or_formula[i] != '-')
                        {
                            is_number = false;
                            break;
                        }
                    }
                    else if(!isdigit(value_or_formula[i]))
                    {
                        is_number = false;
                        break;
                    }
                }
                if (is_number)
                {
                    // It's a pure number → Direct assignment
                    if(strlen(value_or_formula)==1 && value_or_formula[0]=='-')
                    {
                        invalid = true;
                        return;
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
                            invalid = true; // checks for invalid command
                            return;
                        }
                    }
                    // Step 3: Check if formula is valid
                    int count = 0;
                    bool last_was_operator = true;  // Assume first char can be '-' for negatives
                    bool last_char = false;
                    bool last_sign = false;
                    for (int i = 0; value_or_formula[i] != '\0'; i++) 
                    {
                        char ch = value_or_formula[i];

                        if (ch == '+' || ch == '*' || ch == '/') {
                            if(i==0)
                            {
                                invalid = true;
                                return;
                            }
                            count++;
                            if (count > 1) {
                                invalid = true;
                                return;
                            }
                            last_was_operator = true;  // Mark that last char was an operator
                            last_sign = false;
                            last_char = true;
                        } 
                        else if (ch == '-') {
                            // If '-' is the first character or follows another operator, it's part of a negative number
                            if (i == 0 || last_was_operator) {
                                last_was_operator = false;  // Next character should be a digit
                                last_sign = true;
                            } else {
                                count++;
                                if (count > 1) {
                                    invalid = true;
                                    return;
                                }
                                if(i==1 && last_sign==true)
                                {
                                    invalid=true;
                                    return;
                                }
                                last_was_operator = true;  // '-' acts as an operator here
                                last_sign = false;
                            }
                            last_char = true;
                        } 
                        else {
                            if(!isdigit(ch) && last_sign)
                            {
                                invalid = true;
                                return;
                            }
                            last_was_operator = false;  // Reset flag on encountering a number
                            last_sign = false;
                            last_char = false;
                        }
                    }
                    if(last_char)
                    {
                        invalid = true;
                        return;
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
            return;
        }
        invalid = true; // if none return
        return;
    }
    unrecognise = true; // if none return
    return;
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Invalid Arguments\n");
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
    char command[100]; // Max command length can be around 25-30 characters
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
        invalid = false;
        unrecognise = false;
        invalid_range = false;
        cycle_detected = false;
        if (!fgets(command, sizeof(command), stdin))
        {
            break;
        } // Read command from stdin and checks whether command is in size of command buffer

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