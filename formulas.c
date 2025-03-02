#include "formulas.h"

void set_cell_value(int row, int col, int value)
{
    // printf("in set_value\n"); // DEBUG STATEMENT
    // If the cell previously had a formula, remove dependencies
    if (grid[row][col]->is_formula)
    {
        remove_old_dependencies(row, col);
        grid[row][col]->is_formula = false;
    }
    if (grid[row][col]!=NULL){
        free(grid[row][col]->formula);}
    grid[row][col]->formula=NULL;
    // Assign the new value
    grid[row][col]->value = value;
    grid[row][col]->is_error = false;
    // printf("%d\n", grid[row][col]->adj_count); // DEBUG STATEMENT
    // printf("DEBUG: grid[%d][%d] adj count is %d\n",row,col,grid[row][col]->adj_count);
    if (grid[row][col]->adj_count > 0)
    {   
        SetNode *root=grid[row][col]->adj_set;
        recalculate_with_toposort(row, col);
    }
    // Trigger recalculation for dependent cells
}

void adding_removing_edge(int row,int col,const char *formula)
{
    // Handle range queries (MIN, MAX, SUM, AVG, STDEV)
    char function[6], range[20];
    if ((!(strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')')) &&
    sscanf(formula, "%[^()](%[^)])", function, range) == 2)  // Checks whether it is not SLEEP and if not, breaks into function,range 
    {
        int start_row, start_col, end_row, end_col;
        if (!(strcmp(function, "MIN") == 0 || strcmp(function, "MAX") == 0 ||
              strcmp(function, "SUM") == 0 || strcmp(function, "STDEV") == 0 ||
              strcmp(function, "AVG") == 0)) // Checks that if function matches one of these --- if not, invalid is set
        {
            invalid = true;
            return;
        }
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            invalid_range = true; // if parsing returned false, invalid range is set
            return;
        }
        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            invalid_range = true; // checks that given formula is within the grid
            return;
        }
    
        // Remove old dependencies before adding new ones
        remove_old_dependencies(row, col);
        // Add edges from all range cells to the given cell
        for (int i = start_row; i <= end_row; i++)
        {
            for (int j = start_col; j <= end_col; j++)

            {
                add_dependency(i, j, row, col);
            }
        }
    }
    else if (strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')') // if SLEEP function
    {
        char sleep_param[7];
        strncpy(sleep_param, formula + 6, strlen(formula) - 7);
        sleep_param[strlen(formula) - 7] = '\0'; // terminating null character
        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
        {
            invalid = true;  // if invalid cell passed in sleep function
            return;
        }
        if (ref_row >= rows || ref_col >= cols)
        {
            invalid = true; // checks that given cell is within the grid
            return;
        }
        remove_old_dependencies(row, col);
        add_dependency(ref_row, ref_col, row, col);
    }
    else
    {
        update_dependencies(row, col, formula);
        // printf("hi");
    }
}

void set_cell_formula(int row, int col, const char *formula)
{
    // printf("in set cell formula\n"); // DEBUG STATEMENT
    // printf("%s\n",formula); // DEBUG STATEMENT
    
    // Step 1: Store old formula before modifying it
    char *old_formula;
    // printf("formula in %d,%d before cycle is %s\n",row+1,col+1,grid[row][col]->formula); // DEBUG STATEMENT
    if (grid[row][col]->formula!=NULL)
    {
        old_formula=(char*)malloc(25*sizeof(char));
        strcpy(old_formula, grid[row][col]->formula);
    }
    else
    {
        old_formula=(char*)malloc(sizeof(char));
        old_formula[0]='\0';
    }
    bool old_is_formula = grid[row][col]->is_formula;

    // Step 2: Remove previous edges and add new
    // printf("invalid range is %d\n",invalid_range);

    adding_removing_edge(row,col,formula); 
    // printf("invalid range is %d\n",invalid_range);
    // printf("invalid is %d\n",invalid);
    if(invalid || invalid_range)
    {
        return;
    }

    // Step 3: Updated the formula too
    grid[row][col]->is_formula = true;
    if (grid[row][col]->formula==NULL){
        grid[row][col]->formula = (char *)malloc(25*sizeof(char));}
    strcpy(grid[row][col]->formula, formula);
    // printf("%s\n",grid[row][col]->formula); // DEBUG STATEMENT

    // Step 4: Detect cycles in the affected subgraph using BFS cycle check
    if (bfs_cycle_check(row, col))
    {
        cycle_detected = true;
        // Revert dependencies if a cycle is found
        adding_removing_edge(row,col,old_formula);
        grid[row][col]->is_formula = old_is_formula;
        free(grid[row][col]->formula);
        if (old_formula[0]=='\0'){grid[row][col]->formula=NULL;}
        else
        {
            grid[row][col]->formula = (char *)malloc(25*sizeof(char));
            strcpy(grid[row][col]->formula, old_formula);  // updated old formula again
        }
        free(old_formula);
        return;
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
}

int evaluate_formula(int row, int col)
{
    if (grid[row][col] == NULL || !grid[row][col]->is_formula)
    {
        return (grid[row][col] != NULL) ? grid[row][col]->value : 0; // Return direct value
    }
    grid[row][col]->is_error=false;

    char formula_copy[25];
    strncpy(formula_copy, grid[row][col]->formula, sizeof(formula_copy) - 1);
    formula_copy[sizeof(formula_copy) - 1] = '\0'; // Ensure null-termination

    char function[6], range[14];

    if ((!(strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')) && sscanf(formula_copy, "%[^()](%[^)])", function, range) == 2)
    {
        err = false;
        int start_row, start_col, end_row, end_col;
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            invalid_range = true;
            return 0;
        }
        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            invalid_range = true;
            return 0;
        }
        if (strcmp(function, "MIN") == 0)
        {
            int ans = min_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "MAX") == 0)
        {
            int ans = max_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "SUM") == 0)
        {
            int ans = sum_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "AVG") == 0)
        {
            int ans = avg_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "STDEV") == 0)
        {
            int ans = stddev_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else
        {
            invalid = true;
            return 0;
        }
    }
    else if (strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')
    {
        char sleep_param[7]; // Buffer to hold the parameter inside SLEEP()
        strncpy(sleep_param, formula_copy + 6, strlen(formula_copy) - 7);
        sleep_param[strlen(formula_copy) - 7] = '\0'; // Null-terminate the extracted value
        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
        {
            invalid = true;
            return 0;
        }
        if (ref_row >= rows || ref_col >= cols)
        {
            invalid = true;
            return 0;
        }
        if (grid[ref_row][ref_col]->is_error)
        {
            grid[row][col]->is_error = true;
            return 0;
        }
        int halt = 0;
        halt = grid[ref_row][ref_col]->value;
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
    int result = 0, value = 0;
    char last_operator = '+'; // Default to addition if no operator found
    char *ptr = formula_copy;
    // printf("%s\n",formula_copy); // DEBUG STATEMENT
    while (*ptr)
    {
        while (*ptr == ' ')
            ptr++;

        if (isalpha(*ptr))
        {
            char ref[7];
            int ref_row, ref_col, i = 0;

            while (isalpha(*ptr) || isdigit(*ptr))
            {
                ref[i++] = *ptr++;
            }
            ref[i] = '\0'; // stored the cell string in ref
            if (!(parse_cell_reference(ref, &ref_row, &ref_col)))
            {
                invalid = true; // invalid cell
                return 0;
            }
            else
            {
                if (ref_row >= rows || ref_col >= cols)
                {
                    invalid=true;
                    return 0;
                }
                if (grid[ref_row][ref_col]->is_error)
                {
                    grid[row][col]->is_error = true;
                    return 0;
                }
                else 
                {
                    value = grid[ref_row][ref_col]->value;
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
                grid[row][col]->is_error = true;
                return 0;
            }
            else
            {
                result /= value;
            }
        }

        while (*ptr == ' ')
            ptr++; 

        if (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/')
        {
            last_operator = *ptr;
            ptr++;
        }
    }
    return result;
}