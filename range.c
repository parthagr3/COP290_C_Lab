#include "range.h"

bool compute_range_values(int start_row, int start_col, int end_row, int end_col,
                          long int *min_value, long int *max_value, int *sum, int *count)
{
    *min_value = INT_MAX; // Initialize to maximum possible integer
    *max_value = INT_MIN; // Initialize to minimum possible integer
    *sum = 0;
    *count = 0;
    for (int i = start_row; i <= end_row; i++)
    {
        for (int j = start_col; j <= end_col; j++)
        {
            int cell_value = 0;
            if (grid[i][j]->is_error)
            {
                // printf("DEBUG: Skipping ERR cell at [%d, %d]\n", i + 1, j + 1); // DEBUG STATEMENT
                return false;
            }
            else
            {   
                cell_value = grid[i][j]->value;
            }
            if (*count == 0)
            {   
                *min_value = *max_value = cell_value; // Set initial values
            }
            else
            {
                if (cell_value < *min_value)
                    *min_value = cell_value;
                if (cell_value > *max_value)
                    *max_value = cell_value;
            }

            *sum += cell_value;
            (*count)++;
        }
    }
    return true;
}

int min_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        invalid_range = true;
        return 0;
    }

    if (compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        return min_value;
    }
    else
    {
        err = true;
        return 0;
    }
}

int max_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        invalid_range = true;
        return 0;
    }

    if(compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        return max_value;
    }
    else
    {
        err = true;
        return 0;
    }
}

int sum_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        invalid_range = true;
        return 0;
    }

    if(compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        return sum;
    }
    else
    {
        err = true;
        return 0;
    }
}

int avg_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        invalid_range = true;
        return 0;
    }

    if(compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        return (int)(round((count > 0) ? ((double)sum / count) : 0.0));
    }
    else
    {
        err = true;
        return 0;
    }
}

int stddev_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        invalid_range = true;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);
    if(!compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        err = true;
        return 0;
    }
    double mean = (count > 0) ? ((double)sum / count) : 0.0;
    double variance = 0.0;

    for (int i = start_row; i <= end_row; i++)
    {
        for (int j = start_col; j <= end_col; j++)
        {
            int cell_value = 0;
            if (grid[i][j] == NULL)
            {
                cell_value = 0;
            }
            else
            {
                cell_value = grid[i][j]->value;
            }

            variance += (cell_value - mean) * (cell_value - mean);
        }
    }

    return (int)(round(sqrt(variance / count)));
}