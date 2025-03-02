#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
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
    set_cell_formula(1, 1, "A1+5");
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
    set_cell_formula(2, 2, "B1+C1");
    if (exists_in_set(grid[0][1]->adj_set, 2, 2) && exists_in_set(grid[0][2]->adj_set, 2, 2))
    {
        printf("✅ Passed: Dependency tracking\n");
    }
    else
    {
        printf("❌ Failed: Dependencies not added properly\n");
    }
}

void test_cycle_detection()
{
    printf("Running test_cycle_detection...\n");
    set_cell_formula(3, 3, "D4");
    set_cell_formula(4, 4, "C3");
    set_cell_formula(3, 3, "D4+C3"); // Creates a cycle

    if (bfs_cycle_check(3, 3))
    {
        printf("✅ Passed: Cycle detected successfully\n");
    }
    else
    {
        printf("❌ Failed: Cycle detection failed\n");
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

void test_memory_usage()
{
    printf("Running test_memory_usage...\n");
    set_cell_formula(8, 8, "SUM(A1:Z10)");
    remove_old_dependencies(8, 8);
    if (!grid[8][8]->adj_set)
    {
        printf("✅ Passed: Memory freed after removing dependencies\n");
    }
    else
    {
        printf("❌ Failed: Memory not freed properly\n");
    }
}

int main()
{
    printf("=== Running Tests ===\n");
    initialize_grid();

    test_set_cell_value();
    test_set_formula();
    test_dependency_tracking();
    // test_cycle_detection();
    test_range_queries();
    test_avg_query();
    test_memory_usage();

    free_grid();
    printf("=== All Tests Completed ===\n");
    return 0;
}