#include "globals.h"
#include "bfs_and_toposort.h"
#include "queue.h"
#include "range.h"
#include "set.h"
#include "grid.h"
#include "dependency.h"

void bfs(int start_row, int start_col)
{
    // Step 1: Allocate dynamic memory for BFS
    ArrayQueue *queue = create_queue();

    // Allocate visited array dynamically to prevent stack overflow
    int *visited = calloc(rows * cols, sizeof(int));
    if (!visited)
    {
        printf("Memory allocation failed for visited\n");
        exit(1);
    }

    // Initialize queue with the start cell
    enqueue(queue, start_row, start_col);
    grid[start_row][start_col]->in_degree = 0; // Initialize in-degree for start cell

    while (!is_empty(queue))
    {
        int row, col;
        dequeue(queue, &row, &col);

        if (!grid[row][col])
        {
            printf("Skipping NULL cell at [%d, %d]\n", row, col);
            continue;
        }

        Cell *cell = grid[row][col];

        // Avoid revisiting nodes
        if (visited[row * cols + col])
        {
            continue;
        }
        visited[row * cols + col] = 1;

        // Step 2: Visit all children using in-order traversal of `adj_set`
        SetNode *root = cell->adj_set;
        if (!root) continue;

        // Dynamic stack for in-order traversal
        int stack_capacity = 2;
        SetNode **stack = (SetNode **)malloc(stack_capacity * sizeof(SetNode *));
        if (!stack)
        {
            printf("Memory allocation failed for stack\n");
            exit(1);
        }

        int top = -1;
        SetNode *current = root;

        while (current || top != -1)
        {
            // Traverse left subtree first
            while (current)
            {
                // Resize stack if needed
                if (top + 1 >= stack_capacity)
                {
                    stack_capacity *= 2;
                    stack = (SetNode **)realloc(stack, stack_capacity * sizeof(SetNode *));
                    if (!stack)
                    {
                        printf("Memory reallocation failed for stack\n");
                        exit(1);
                    }
                }
                stack[++top] = current;
                current = current->left;
            }

            // Process node
            current = stack[top--];
            int dep_row = current->row;
            int dep_col = current->col;

            if (grid[dep_row][dep_col])
            {
                grid[dep_row][dep_col]->in_degree = 0; // Reset in-degree

                // Step 3: Add child to queue if not visited
                if (!visited[dep_row * cols + dep_col])
                {
                    enqueue(queue, dep_row, dep_col);
                }
            }

            // Move to right subtree
            current = current->right;
        }

        free(stack); // Free dynamically allocated stack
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
    bfs(start_row, start_col);
    ArrayQueue *queue = create_queue();

    // Allocate visited array dynamically to prevent stack overflow
    int *visited = calloc(rows * cols, sizeof(int));
    if (!visited)
    {
        printf("Memory allocation failed for visited\n");
        exit(1);
    }

    // Initialize queue with the start cell
    enqueue(queue, start_row, start_col);
    grid[start_row][start_col]->in_degree = 0; // Initialize in-degree for start cell

    while (!is_empty(queue))
    {
        int row, col;
        dequeue(queue, &row, &col);

        // Check for NULL before accessing
        if (!grid[row][col])
        {
            printf("Skipping NULL cell at [%d, %d]\n", row, col);
            continue;
        }

        Cell *cell = grid[row][col];

        // Avoid revisiting cells
        if (visited[row * cols + col])
        {
            continue;
        }
        visited[row * cols + col] = 1;

        // Step 2: Visit all children using in-order traversal of `adj_set`
        SetNode *root = cell->adj_set;
        if (!root) continue;

        // Initialize stack for iterative in-order traversal
        int stack_capacity = 2;
        SetNode **stack = (SetNode **)malloc(stack_capacity * sizeof(SetNode *));
        if (!stack)
        {
            printf("Memory allocation failed for stack\n");
            exit(1);
        }

        int top = -1;
        SetNode *current = root;

        while (current || top != -1)
        {
            // Traverse left subtree first
            while (current)
            {
                // Resize stack if needed
                if (top + 1 >= stack_capacity)
                {
                    stack_capacity *= 2;
                    stack = (SetNode **)realloc(stack, stack_capacity * sizeof(SetNode *));
                    if (!stack)
                    {
                        printf("Memory reallocation failed for stack\n");
                        exit(1);
                    }
                }
                stack[++top] = current;
                current = current->left;
            }

            // Process node
            current = stack[top--];
            int dep_row = current->row;
            int dep_col = current->col;

            if (grid[dep_row][dep_col])
            {
                grid[dep_row][dep_col]->in_degree++; // Update in-degree

                // Step 3: Add child to queue if not visited
                if (!visited[dep_row * cols + dep_col])
                {
                    enqueue(queue, dep_row, dep_col);
                }
            }

            // Move to right subtree
            current = current->right;
        }

        free(stack); // Free dynamically allocated stack
    }

    // Free dynamically allocated memory
    free(visited);
    free_queue(queue);
}

void recalculate_with_toposort(int start_row, int start_col)
{
    // Step 1: Identify affected subgraph using BFS
    compute_in_degree(start_row, start_col);

    // Step 2: Initialize queue
    
    ArrayQueue *queue = create_queue();
    enqueue(queue, start_row, start_col);

    bool has_error = false;

    // Step 3: Process the queue in topological order
    while (!is_empty(queue))
    {
        int row, col;
        // printf("before queue\n"); // DEBUG STATEMENT
        dequeue(queue, &row, &col);

        // 🚨 Check if grid[row][col] exists
        
        // printf("Processing cell [%d, %d]\n", row, col); // DEBUG STATEMENT
        grid[row][col]->is_error = false;


        // Step 5: Update value or mark as "ERR"
        if (has_error)
        {
            printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1);
            grid[row][col]->is_error = true;
        }
        else
        {
            printf("DEBUG: Evaluating formula for [%d, %d]\n", row, col);
            grid[row][col]->value = evaluate_formula(row, col);
            if (grid[row][col]->is_error)
            {
                has_error = true;
            }
        }

        // Step 6: Process children using In-Order Traversal of `adj_set`
        // printf("before set in topo\n"); // DEBUG STATEMENT
        SetNode *root = grid[row][col]->adj_set;
        if (root)
        {
            printf("Traversing adj_set for [%d, %d]\n", row, col);

            int stack_capacity = 2;
            SetNode **stack = (SetNode **)malloc(stack_capacity * sizeof(SetNode *));
            if (!stack)
            {
                printf("Memory allocation failed for stack\n");
                exit(1);
            }

            int top = -1;
            SetNode *current = root;

            while (current || top != -1)
            {
                while (current)
                {
                    //  Resize stack if needed
                    if (top + 1 >= stack_capacity)
                    {
                        stack_capacity *= 2;
                        printf("before stack allocation\n");
                        stack = (SetNode **)realloc(stack, stack_capacity * sizeof(SetNode *));
                        printf("after stack allocation\n");
                        if (!stack)
                        {
                            printf("Memory reallocation failed for stack\n");
                            exit(1);
                        }
                    }
                    stack[++top] = current;
                    current = current->left;
                }

                // Process node
                current = stack[top--];
                int dep_row = current->row;
                int dep_col = current->col;

                if (grid[dep_row][dep_col])
                {
                    printf("Reducing in-degree of [%d, %d]\n", dep_row, dep_col);
                    grid[dep_row][dep_col]->in_degree--;

                    if (grid[dep_row][dep_col]->in_degree == 0)
                    {
                        enqueue(queue, dep_row, dep_col);
                    }
                }

                current = current->right;
            }

            free(stack);
        }
        else
        {
            printf("No adj_set for [%d, %d]\n", row, col);
        }
    }

    // Step 7: Free queue
    free_queue(queue);
}
