#include "globals.h"
#include "grid.h"
#include "formulas.h"
#include "range.h"
#include "parse.h"

void compute_range_values(int start_row, int start_col, int end_row, int end_col,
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
            // printf("mkc");// DEBUG STATEMENT
            allocate_row(i);
            allocate_col(j);

            int cell_value = 0;
            if (grid[i][j] == NULL)
            {
                // printf("mkc");
                cell_value = 0;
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
}

int min_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);
    return min_value;
}

int max_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);
    return max_value;
}

int sum_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);
    return sum;
}

int avg_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);
    return (int)((count > 0) ? ((double)sum / count) : 0.0);
}

int stddev_range(const char *range)
{
    int start_row, start_col, end_row, end_col, sum, count;
    long int min_value, max_value;
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count);

    double mean = (count > 0) ? ((double)sum / count) : 0.0;
    double variance = 0.0;

    for (int i = start_row; i <= end_row; i++)
    {
        for (int j = start_col; j <= end_col; j++)
        {
            allocate_row(i);
            allocate_col(j);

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

    return (int)(sqrt(variance / count));
}