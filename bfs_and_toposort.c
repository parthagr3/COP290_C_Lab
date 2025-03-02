#include "bfs_and_toposort.h"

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

    // bool has_error = false;

    // Step 3: Process the queue in topological order
    while (!is_empty(queue))
    {
        int row, col;
        dequeue(queue, &row, &col);
        // printf("Processing cell [%d, %d]\n", row, col); // DEBUG STATEMENT
        grid[row][col]->is_error = false;
        int initial_value=grid[row][col]->value;
        // printf("DEBUG: Evaluating formula for [%d, %d]\n", row+1, col+1); // DEBUG STATEMENT 
        if (grid[row][col]->formula!=NULL){
        if (!(strncmp(grid[row][col]->formula, "AVG(", 4) == 0 &&
        strncmp(grid[row][col]->formula, "SUM(", 4) == 0)) {
        grid[row][col]->value = evaluate_formula(row, col);
        }}
        else{

            grid[row][col]->value = evaluate_formula(row, col);

        }
        // Step 6: Process children using In-Order Traversal of `adj_set`
        // printf("before set in topo\n"); // DEBUG STATEMENT
        SetNode *root = grid[row][col]->adj_set;
        if (root)
        {
            // printf("Traversing adj_set for [%d, %d]\n", row+1, col+1); // DEBUG STATEMENT 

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
                        // printf("before stack allocation\n");  // DEBUG STATEMENT
                        stack = (SetNode **)realloc(stack, stack_capacity * sizeof(SetNode *));
                        // printf("after stack allocation\n"); // DEBUG STATEMENT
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

                if (grid[dep_row][dep_col]){
                  if (grid[dep_row][dep_col]->formula!=NULL){
                    printf("%s\n",grid[dep_row][dep_col]->formula + 4);

                  if (strncmp(grid[dep_row][dep_col]->formula, "SUM(", 4) == 0) {
                    grid[dep_row][dep_col]->value-=initial_value;
                    grid[dep_row][dep_col]->value+=grid[row][col]->value;

                    }
                    else if(strncmp(grid[dep_row][dep_col]->formula, "AVG(", 4) == 0)
                    {
                        int start_row, start_col, end_row, end_col;

                    // Extract the range from the formula (skip "AVG(" and remove closing ")")
                    char range[20];
                    // printf("%s\n",grid[dep_row][dep_col]->formula + 4);
                
                    strncpy(range, grid[dep_row][dep_col]->formula + 4, strlen(grid[dep_row][dep_col]->formula) - 5);
                    range[strlen(grid[dep_row][dep_col]->formula) - 5] = '\0';  

                    if (parse_range(range, &start_row, &start_col, &end_row, &end_col)) {
                        // Compute count in O(1)
                        int count = (end_row - start_row + 1) * (end_col - start_col + 1);

                        
                        grid[dep_row][dep_col]->value -= initial_value / count;  // Remove old contribution
                        grid[dep_row][dep_col]->value += grid[row][col]->value / count;  // Add new contribution
            
                    }
                }
            }

                    // printf("Reducing in-degree of [%d, %d]\n", dep_row, dep_col); // DEBUG STATEMENT 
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
            // printf("No adj_set for [%d, %d]\n", row, col); 
        }
    }

    // Step 7: Free queue
    free_queue(queue);
}
