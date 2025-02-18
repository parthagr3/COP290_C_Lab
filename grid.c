#include "grid.h"
#include "globals.h"

void initialize_grid()
{
    grid = (Cell ***)calloc(VISIBLE_ROWS, sizeof(Cell **));
    if (!grid)
    {
        printf("Memory allocation failed for grid rows. Exiting.\n");
        exit(1);
    }

    for (int i = 0; i < VISIBLE_ROWS; i++)
    {
        grid[i] = (Cell **)calloc(VISIBLE_COLS, sizeof(Cell *));
        max_row_allocated = i;
        if (!grid[i])
        {
            printf("Memory allocation failed for row %d. Exiting.\n", i);
            exit(1);
        }
    }
    max_col_allocated = VISIBLE_COLS - 1;
}

void get_column_label(int col, char *label)
{
    int index = 0;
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

void allocate_row(int row)
{
    // If the requested row index exceeds max allocated rows, grow exponentially
    if (row >= max_row_allocated)
    {
        int new_size = max_row_allocated == 0 ? 1 : max_row_allocated * 2;
        while (new_size <= row)
        {
            new_size *= 2; // Ensure the new size is at least row + 1
        }

        // Reallocate the grid with the new size
        grid = (Cell ***)realloc(grid, new_size * sizeof(Cell **));
        if (!grid)
        {
            printf("Memory allocation failed while expanding rows. Exiting.\n");
            exit(1);
        }

        // Initialize new row pointers to NULL
        for (int i = max_row_allocated + 1; i < new_size; i++)
        {
            grid[i] = NULL;
        }

        max_row_allocated = new_size - 1;
    }

    // Ensure the row is allocated
    if (grid[row] == NULL)
    {
        grid[row] = (Cell **)calloc(max_col_allocated + 1, sizeof(Cell *));
        if (!grid[row])
        {
            printf("Memory allocation failed for row %d. Exiting.\n", row);
            exit(1);
        }
    }
}

void allocate_col(int col)
{
    if (col >= max_col_allocated)
    {
        int new_size = max_col_allocated == 0 ? 1 : max_col_allocated * 2;
        while (new_size <= col)
        {
            new_size *= 2; // Ensure the new size is at least col + 1
        }

        for (int i = 0; i <= max_row_allocated; i++)
        {
            if (grid[i] == NULL)
            {
                grid[i] = (Cell **)calloc(new_size, sizeof(Cell *));
            }
            else
            {
                grid[i] = (Cell **)realloc(grid[i], new_size * sizeof(Cell *));
            }

            if (!grid[i])
            {
                printf("Memory allocation failed while expanding columns. Exiting.\n");
                exit(1);
            }

            for (int j = max_col_allocated + 1; j < new_size; j++)
            {
                grid[i][j] = NULL;
            }
        }

        max_col_allocated = new_size - 1;
    }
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
            if (grid[i][j] == NULL)
            {
                printf("%4d", 0);
            }
            else if (grid[i][j]->is_error)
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
    for (int i = 0; i <= max_row_allocated; i++)
    {
        if (grid[i] != NULL)
        {
            for (int j = 0; j <= max_col_allocated; j++)
            {
                if (grid[i][j] != NULL)
                {
                    free(grid[i][j]);
                }
            }
            free(grid[i]);
        }
    }
    free(grid);
}