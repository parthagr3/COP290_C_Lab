#include "grid.h"

void initialize_grid()
{
    // Allocate memory for row pointers
    grid = (Cell ***)malloc(rows * sizeof(Cell **));
    allocated_nodes = (Cell *)malloc(rows * cols * sizeof(Cell));
    if (!grid)
    {
        printf("Memory allocation failed for grid rows. Exiting.\n");
        exit(1);
    }

    // Allocate memory for each row and its column pointers
    for (int i = 0; i < rows; i++)
    {
        grid[i] = (Cell **)malloc(cols * sizeof(Cell *));
        if (!grid[i])
        {
            printf("Memory allocation failed for row %d. Exiting.\n", i);
            exit(1);
        }

        // Allocate memory for each cell in the row
        for (int j = 0; j < cols; j++)
        {
            // grid[i][j] = (Cell *)malloc(sizeof(Cell));
            grid[i][j] = &allocated_nodes[i * cols + j];
            if (!grid[i][j])
            {
                printf("Memory allocation failed for cell (%d, %d). Exiting.\n", i, j);
                exit(1);
            }

            // Initialize cell values
            grid[i][j]->value = 0;
            grid[i][j]->formula = NULL; // Empty formula
            grid[i][j]->sum = 0;
            grid[i][j]->var = 0.0;

            grid[i][j]->is_formula = false;
            grid[i][j]->adj_count = 0;
            grid[i][j]->is_error = false;
            grid[i][j]->in_degree = 0;
        }
    }
}

void get_column_label(int col, char *label)
{
    col++; // Convert zero-based index to 1-based (Excel-style)
    char temp[MAX_COL_HEADER_LEN + 1];
    int temp_index = 0;

    while (col > 0)
    {
        col--; // Convert to 0-based letter index
        temp[temp_index++] = 'A' + (col % 26);
        col /= 26;
    }

    // Reverse string
    for (int i = 0; i < temp_index; i++)
    {
        label[i] = temp[temp_index - 1 - i];
    }
    label[temp_index] = '\0';
}

void display_grid()
{
    printf("   ");
    char col_label[MAX_COL_HEADER_LEN + 1];
    
    for (int j = view_col; j < view_col + VISIBLE_COLS && j < cols; j++)
    {
        get_column_label(j, col_label);
        printf("%4s", col_label);
    }
    printf("\n");

    for (int i = view_row; i < view_row + VISIBLE_ROWS && i < rows; i++)
    {
        printf("%3d", i + 1); // Row numbers

        for (int j = view_col; j < view_col + VISIBLE_COLS && j < cols; j++)
        {
            if (grid[i][j]->is_error)
            {
                printf("%4s", "ERR");
            }
            else
            {
                printf("%4d", grid[i][j]->value);
            }
        }
        printf("\n");
    }
    
}

void free_grid()
{
    for (int i = 0; i < rows; i++)
    {
        // if (grid[i] != NULL)
        // {
        //     for (int j = 0; j < cols; j++)
        //     {
        //         if (grid[i][j] != NULL)
        //         {
        //             free(grid[i][j]);
        //         }
        //     }
        free(grid[i]);
    }
    free(allocated_nodes);
    free(grid);
}