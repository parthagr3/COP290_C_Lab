#include "globals.h"
#include "bfs_and_toposort.h"
#include "queue.h"
#include "range.h"
#include "grid.h"
#include "dependency.h"

void bfs(int start_row, int start_col)
{
    // Step 1: Allocate dynamic memory for affected cells
    ArrayQueue *queue = create_queue(rows * cols);

    // Allocate visited array dynamically to prevent stack overflow
    int *visited = calloc(rows * cols, sizeof(int));
    if (!visited)
    {
        printf("Memory allocation failed for visited\n");
        exit(1);
    }

    // Initialize queue with the start cell

    enqueue(queue, start_row, start_col);
    grid[start_row][start_col]->in_degree = 0; // Initialize in_degree for start cell
    while (!is_empty(queue))
    {

        int row;
        int col;
        dequeue(queue, &row, &col);

        // printf("loda Processing %d %d\n", row, col);

        Cell *cell = grid[row][col];
        if (visited[row * cols + col] == 1)
        {
            continue;
        }
        visited[row * cols + col] = 1;

        // Reset the subgraph in_degree before updating it

        // Step 2: Visit all children (outgoing edges)
        for (int i = 0; i < cell->adj_count; i++)
        {
            int dep_row = cell->adj_list[i][0];
            int dep_col = cell->adj_list[i][1];

            // Update the subgraph in_degree inside the struct

            grid[dep_row][dep_col]->in_degree = 0; // Update field in struct
            // printf("indegree mkc %d\n", grid[dep_row][dep_col]->in_degree);

            // Step 3: Add child to queue if not visited
            if (!visited[dep_row * cols + dep_col])
            {

                enqueue(queue, dep_row, dep_col);
            }
        }
    }
    // Free dynamically allocated memory
    free(visited);
    free_queue(queue);
}
bool bfs_cycle_check(int start_row, int start_col)
{
    // printf("Checking for cycle using BFS...\n"); // DEBUG STATEMENT
    // Step 1: Compute subgraph indegree before BFS
    // bfs(start_row, start_col);
    compute_in_degree(start_row, start_col);
    if (grid[start_row][start_col]->in_degree > 0)
    {
        cycle_detected = 1;
        return true;
    }
    else
    {
        return false;
    }
}

void compute_in_degree(int start_row, int start_col)
{
    // Step 1: Initialize BFS structures
    // printf("Computing subgraph in_degree...\n"); // DEBUG STATEMENT
    bfs(start_row, start_col);
    ArrayQueue *queue = create_queue(rows * cols);

    // Allocate visited array dynamically to prevent stack overflow
    int *visited = calloc(rows * cols, sizeof(int));
    if (!visited)
    {
        printf("Memory allocation failed for visited\n");
        exit(1);
    }

    // Initialize queue with the start cell

    enqueue(queue, start_row, start_col);
    grid[start_row][start_col]->in_degree = 0; // Initialize in_degree for start cell
    while (!is_empty(queue))
    {
        int row, col;
        dequeue(queue, &row, &col);

        // printf("loda Processing %d %d\n", row, col); // DEBUG STATEMENT

        Cell *cell = grid[row][col];
        if (visited[row * cols + col] == 1)
        {
            continue;
        }
        visited[row * cols + col] = 1;

        // Reset the subgraph in_degree before updating it

        // Step 2: Visit all children (outgoing edges)
        for (int i = 0; i < grid[row][col]->adj_count; i++)
        {
            int dep_row = grid[row][col]->adj_list[i][0];
            int dep_col = grid[row][col]->adj_list[i][1];

            // Update the subgraph in_degree inside the struct

            grid[dep_row][dep_col]->in_degree++; // Update field in struct
            // printf("indegree mkc %d\n", grid[dep_row][dep_col]->in_degree); // DEBUG STATEMENT

            // Step 3: Add child to queue if not visited
            if (!visited[dep_row * cols + dep_col])
            {

                enqueue(queue, dep_row, dep_col);
            }
        }
    }

    // Free dynamically allocated memory
    free(visited);
    free_queue(queue);
}

void recalculate_with_toposort(int start_row, int start_col)
{
    // Step 1: Identify affected subgraph using BFS
    // bfs(start_row, start_col);
    // printf("fgghkhl"); // DEBUG STATEMENT
    // bfs(start_row, start_col);
    compute_in_degree(start_row, start_col);
    // Step 2: Initialize queue and track processed nodes
    ArrayQueue *queue = create_queue(rows * cols);

    // Step 3: Start with Only `start_row, start_col`
    enqueue(queue, start_row, start_col);

    // Step 4: Process the queue in topological order
    while (!is_empty(queue))
    {
        int row, col;
        dequeue(queue, &row, &col);
        // printf("hihg"); // DEBUG STATEMENT
        // printf("Processing %d %d\n", row, col); // DEBUG STATEMENT
        grid[row][col]->is_error = 0;

        // Step 5: Check for errors (propagate "ERR" from parents)
        int has_error = 0;
        if (grid[row][col] && grid[row][col]->rev_adj_count > 0)
        {
            for (int k = 0; k < grid[row][col]->rev_adj_count; k++)
            {
                int parent_row = grid[row][col]->rev_adj_list[k][0];
                int parent_col = grid[row][col]->rev_adj_list[k][1];

                if (grid[parent_row][parent_col] && grid[parent_row][parent_col]->is_error)
                {
                    has_error = 1;
                    break;
                }
            }
        }

        // Step 6: Update value or mark as "ERR"
        if (has_error)
        {
            printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1); // DEBUG STATEMENT
            grid[row][col]->is_error = 1;
        }
        else
        {
            // printf("DEBUG: Recalculating [%d, %d]\n", row + 1, col + 1); // DEBUG STATEMENT
            grid[row][col]->value = evaluate_formula(row, col);
        }

        // Step 7: Process children
        // printf("%d\n",affected_size);
        for (int k = 0; k < grid[row][col]->adj_count; k++)
        {
            int dep_row = grid[row][col]->adj_list[k][0];
            int dep_col = grid[row][col]->adj_list[k][1];
            // printf("Processing in topo %d %d\n", dep_row, dep_col); // DEBUG STATEMENT
            // printf("indegree %d\n", grid[dep_row][dep_col]->in_degree); // DEBUG STATEMENT

            grid[dep_row][dep_col]->in_degree--;
            if (grid[dep_row][dep_col]->in_degree == 0)
            {
                enqueue(queue, dep_row, dep_col);
            }
        }
    }

    // // Step 8: Reset in_degree for all affected cells
    // for (int i = 0; i < affected_size; i++) {
    //     affected_cells[i].in_degree = 0;
    // }

    // Step 9: Free memory (Only Free Affected Cells)

    free_queue(queue);
}
