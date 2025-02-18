#include "parse.h"
#include "globals.h"
#include "grid.h"

int parse_cell_reference(const char *cell_ref, int *row, int *col)
{
    *col = 0;
    int i = 0;

    while (isalpha(cell_ref[i]))
    {
        *col = *col * 26 + (toupper(cell_ref[i]) - 'A' + 1);
        i++;
    }
    *col -= 1; // Convert from 1-based to 0-based indexing

    if (!isdigit(cell_ref[i]))
        return 0;
    *row = atoi(&cell_ref[i]) - 1;

    return (*row >= 0 && *col >= 0);
}

int parse_range(const char *range, int *start_row, int *start_col, int *end_row, int *end_col)
{
    char cell1[10], cell2[10];

    // Split the range into two cell references (e.g., "A1:D10" → "A1" and "D10")
    if (sscanf(range, "%[^:]:%s", cell1, cell2) != 2)
    {
        return 0; // Invalid format
    }

    // Parse individual cell references
    if (!parse_cell_reference(cell1, start_row, start_col) ||
        !parse_cell_reference(cell2, end_row, end_col))
    {
        return 0; // Invalid cell reference
    }

    // Ensure range is valid
    if (*start_row > *end_row || *start_col > *end_col)
    {
        return 0; // Invalid range (should be in top-left to bottom-right order)
    }

    return 1; // Valid range
}