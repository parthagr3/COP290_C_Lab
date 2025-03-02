#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h> // For toupper, isdigit, isalpha
#include <limits.h>
#include <time.h>
#include <math.h>
#include <stdbool.h>
#define MAX_ROWS 1000
#define MAX_COL_HEADER_LEN 4 // Maximum length for "ZZZ"
#define MAX_COLS 18278
#define VISIBLE_ROWS 10
#define VISIBLE_COLS 10
float sleep_time = 0;

// queue struct------------------------------------------------------------------

typedef struct
{
    int **data;   // 2D array to store row & col pairs
    int size;     // Number of elements in the queue
    int front;    // Index of the front element
    int rear;     // Index of the rear element
    int capacity; // Maximum capacity of the queue
} ArrayQueue;

// Function to create a queue with initial capacity 2
ArrayQueue *create_queue()
{
    ArrayQueue *queue = (ArrayQueue *)malloc(sizeof(ArrayQueue));
    queue->capacity = 2; // Start with small capacity
    queue->data = (int **)malloc(queue->capacity * sizeof(int *));

    for (int i = 0; i < queue->capacity; i++)
    {
        queue->data[i] = (int *)malloc(2 * sizeof(int)); // Store (row, col)
    }

    queue->size = 0;
    queue->front = 0;
    queue->rear = 0;
    return queue;
}

// Function to check if queue is empty
bool is_empty(ArrayQueue *queue)
{
    return queue->size == 0;
}

// Function to resize queue dynamically
void resize_queue(ArrayQueue *queue)
{
    int new_capacity = queue->capacity * 2;
    queue->data = (int **)realloc(queue->data, new_capacity * sizeof(int *));

    for (int i = queue->capacity; i < new_capacity; i++)
    {
        queue->data[i] = (int *)malloc(2 * sizeof(int));
    }

    queue->capacity = new_capacity;
}

// Function to enqueue an element (row, col) with dynamic resizing
void enqueue(ArrayQueue *queue, int row, int col)
{
    if (queue->rear == queue->capacity)
    {
        resize_queue(queue); // Double size if needed
    }

    queue->data[queue->rear][0] = row;
    queue->data[queue->rear][1] = col;
    queue->rear++;
    queue->size++;
}

// Function to dequeue an element
void dequeue(ArrayQueue *queue, int *row, int *col)
{
    if (is_empty(queue))
    {
        printf("Queue is empty!\n");
        exit(EXIT_FAILURE);
    }

    *row = queue->data[queue->front][0];
    *col = queue->data[queue->front][1];
    queue->front++;
    queue->size--;
}

// Function to free queue memory
void free_queue(ArrayQueue *queue)
{
    for (int i = 0; i < queue->capacity; i++)
    {
        free(queue->data[i]);
    }
    free(queue->data);
    free(queue);
}
//-----------------------------self-balancing bst---------------------------

// Define a node for the AVL tree-based set
typedef struct SetNode
{
    int row, col;
    int height;
    struct SetNode *left, *right;
} SetNode;
// Function declarations
SetNode *create_node(int row, int col);
int get_height(SetNode *node);
int get_balance(SetNode *node);
SetNode *right_rotate(SetNode *y);
SetNode *left_rotate(SetNode *x);
SetNode *insert_into_set(SetNode *root, int row, int col);
SetNode *find(SetNode *root, int row, int col);
SetNode *remove_node(SetNode *root, int row, int col);
void free_set(SetNode *root);
SetNode *find_min(SetNode *root);
int exists_in_set(SetNode *root, int row, int col);
// Function to create a new node
SetNode *create_node(int row, int col)
{
    SetNode *node = (SetNode *)malloc(sizeof(SetNode));
    if (!node)
    {
        printf("Memory allocation failed for SetNode.\n");
        exit(1);
    }
    node->row = row;
    node->col = col;
    node->height = 1;
    node->left = node->right = NULL;
    return node;
}
// Search for a node in the AVL tree
SetNode *find(SetNode *root, int row, int col) {
    if (!root) return NULL;

    if (root->row == row && root->col == col)
        return root;

    if (row < root->row || (row == root->row && col < root->col))
        return find(root->left, row, col);

    return find(root->right, row, col);
}


// Function to get the height of a node
int get_height(SetNode *node)
{
    return node ? node->height : 0;
}

// Function to get balance factor
int get_balance(SetNode *node)
{
    return node ? get_height(node->left) - get_height(node->right) : 0;
}

// Right rotate
SetNode *right_rotate(SetNode *y)
{
    SetNode *x = y->left;
    SetNode *T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = 1 + (get_height(y->left) > get_height(y->right) ? get_height(y->left) : get_height(y->right));
    x->height = 1 + (get_height(x->left) > get_height(x->right) ? get_height(x->left) : get_height(x->right));

    return x;
}

// Left rotate
SetNode *left_rotate(SetNode *x)
{
    SetNode *y = x->right;
    SetNode *T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = 1 + (get_height(x->left) > get_height(x->right) ? get_height(x->left) : get_height(x->right));
    y->height = 1 + (get_height(y->left) > get_height(y->right) ? get_height(y->left) : get_height(y->right));

    return y;
}

// Insert into the AVL tree-based set
SetNode *insert_into_set(SetNode *root, int row, int col)
{
    if (!root)
        return create_node(row, col);

    // Compare (row, col) to maintain ordering
    if (row < root->row || (row == root->row && col < root->col))
        root->left = insert_into_set(root->left, row, col);
    else if (row > root->row || (row == root->row && col > root->col))
        root->right = insert_into_set(root->right, row, col);
    else
        return root; // Duplicate, do nothing

    // Update height
    root->height = 1 + (get_height(root->left) > get_height(root->right) ? get_height(root->left) : get_height(root->right));

    // Balance the tree
    int balance = get_balance(root);

    // Left Heavy (Right Rotation)
    if (balance > 1 && (row < root->left->row || (row == root->left->row && col < root->left->col)))
        return right_rotate(root);

    // Right Heavy (Left Rotation)
    if (balance < -1 && (row > root->right->row || (row == root->right->row && col > root->right->col)))
        return left_rotate(root);

    // Left-Right Case
    if (balance > 1 && (row > root->left->row || (row == root->left->row && col > root->left->col)))
    {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }

    // Right-Left Case
    if (balance < -1 && (row < root->right->row || (row == root->right->row && col < root->right->col)))
    {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

// Search for (row, col) in the set
int exists_in_set(SetNode *root, int row, int col)
{
    if (!root)
        return 0;

    if (root->row == row && root->col == col)
        return 1;

    if (row < root->row || (row == root->row && col < root->col))
        return exists_in_set(root->left, row, col);

    return exists_in_set(root->right, row, col);
}

// Find the minimum value node in a tree (used for deletion)
SetNode *find_min(SetNode *root)
{
    while (root->left)
        root = root->left;
    return root;
}

// Delete a node from the AVL tree-based set
SetNode *remove_node(SetNode *root, int row, int col)
{
    if (!root)
        return NULL;

    if (row < root->row || (row == root->row && col < root->col))
        root->left = remove_node(root->left, row, col);
    else if (row > root->row || (row == root->row && col > root->col))
        root->right = remove_node(root->right, row, col);
    else
    {
        if (!root->left || !root->right)
        {
            SetNode *temp = root->left ? root->left : root->right;
            free(root);
            return temp;
        }
        else
        {
            SetNode *temp = find_min(root->right);
            root->row = temp->row;
            root->col = temp->col;
            root->right = remove_node(root->right, temp->row, temp->col);
        }
    }

    // Update height
    root->height = 1 + (get_height(root->left) > get_height(root->right) ? get_height(root->left) : get_height(root->right));

    // Balance the tree
    int balance = get_balance(root);

    // Left Heavy (Right Rotation)
    if (balance > 1 && get_balance(root->left) >= 0)
        return right_rotate(root);

    // Right Heavy (Left Rotation)
    if (balance < -1 && get_balance(root->right) <= 0)
        return left_rotate(root);

    // Left-Right Case
    if (balance > 1 && get_balance(root->left) < 0)
    {
        root->left = left_rotate(root->left);
        return right_rotate(root);
    }

    // Right-Left Case
    if (balance < -1 && get_balance(root->right) > 0)
    {
        root->right = right_rotate(root->right);
        return left_rotate(root);
    }

    return root;
}

// Free the AVL tree
void free_set(SetNode *root)
{
    if (!root)
        return;
    free_set(root->left);
    free_set(root->right);
    free(root);
}


//----------------------------self balancing bst struct ends--------------------------------

typedef struct
{
    int value;
    char* formula;
    bool is_formula;
    int adj_count;
    bool is_error;
    SetNode *adj_set;  // Replaces adj_list
    int in_degree; // Needed for Topological Sort
} Cell;
int REF_ROW = 0;
int REF_COL = 0;
int flag = 0;
int prev_flag = 0;
int invalid = 0;
int unrecognise = 0;
int invalid_range = 0;
int cycle_detected = 0;
bool err = false;
clock_t start_time;
clock_t end_time;
Cell ***grid;                                     // 2D array of pointers (rows and cells)
int rows, cols;                                   // Grid dimensions
int view_row = 0, view_col = 0;                   // Current visible window
int max_row_allocated = 0, max_col_allocated = 0; // Maximum allocated rows and columns

void initialize_grid();
void display_grid();
// void allocate_row(int row);
// void allocate_col(int col);
void handle_command(const char *command);
void set_cell_value(int row, int col, int value);
void set_cell_formula(int row, int col, const char *formula);
int evaluate_formula(int row, int col);
int parse_cell_reference(const char *cell_ref, int *row, int *col);
void free_grid();
int parse_range(const char *range, int *start_row, int *start_col, int *end_row, int *end_col);
bool compute_range_values(int start_row, int start_col, int end_row, int end_col,
                          long int *min_value, long int *max_value, int *sum, int *count);
int min_range(const char *range);
int max_range(const char *range);
int sum_range(const char *range);
int avg_range(const char *range);
int stddev_range(const char *range);
void bfs(int row, int col);
void compute_in_degree(int start_row, int start_col);
void recalculate_with_toposort(int start_row, int start_col);
void remove_old_dependencies(int row, int col);
void add_dependency(int from_row, int from_col, int to_row, int to_col);
void update_dependencies(int row, int col, const char *formula);
bool bfs_cycle_check(int start_row, int start_col);

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <rows> <columns>\n", argv[0]);
        return 1;
    }

    rows = atoi(argv[1]);
    cols = atoi(argv[2]);

    if (rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS)
    {
        printf("Invalid grid size. Rows must be 1-%d and columns 1-%d.\n", MAX_ROWS, MAX_COLS);
        return 1;
    }

    initialize_grid();

    char command[256];
    while (1)
    {
        if (!flag)
        {
            if (!prev_flag)
            {
                display_grid();
            }
            else
            {
                prev_flag = 0;
            }
        }
        if (!invalid && !unrecognise && !invalid_range && !cycle_detected)
        {
            printf("[%.1f] (ok) > ", sleep_time); // Placeholder for execution time
        }
        else if (invalid_range)
        {
            printf("[%.1f] (Invalid Range) > ", sleep_time);
        }
        else if (invalid)
        {
            printf("[%.1f] (Invalid Command) > ", sleep_time);
        }
        else if (unrecognise)
        {
            printf("[%.1f] (Unrecognised cmd) > ", sleep_time);
        }
        else if (cycle_detected)
        {
            printf("[%.1f] (Cycle Detected) > ", sleep_time);
        }
        invalid = 0;
        unrecognise = 0;
        invalid_range = 0;
        cycle_detected = 0;
        if (!fgets(command, sizeof(command), stdin))
        {
            break;
        }

        command[strcspn(command, "\n")] = '\0'; // Remove trailing newline
        if (strcmp(command, "q") == 0)
        {
            break;
        }
        start_time = clock();
        handle_command(command);
        end_time = clock();

        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
    }

    free_grid();
    return 0;
}

void initialize_grid()
{
    // Allocate memory for row pointers
    grid = (Cell ***)malloc(rows * sizeof(Cell **));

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
            grid[i][j] = (Cell *)malloc(sizeof(Cell));
            if (!grid[i][j])
            {
                printf("Memory allocation failed for cell (%d, %d). Exiting.\n", i, j);
                exit(1);
            }

            // Initialize cell values
            grid[i][j]->value = 0;
            grid[i][j]->formula = NULL; // Empty formula
            grid[i][j]->is_formula = false;
            // grid[i][j]->adj_list = NULL;
            grid[i][j]->adj_count = 0;
            grid[i][j]->is_error = false;
            grid[i][j]->in_degree = 0;
        }
    }

    max_row_allocated = rows - 1;
    max_col_allocated = cols - 1;
}   



void set_cell_value(int row, int col, int value)
{
    // printf("in set_value\n"); // DEBUG STATEMENT
    // allocate_row(row);
    // allocate_col(col);

    // if (grid[row][col] == NULL)
    // {
    //     grid[row][col] = calloc(1, sizeof(Cell));
    // }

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
    // printf("DEBUG: grid[%d][%d] adj count is %d\n",row,col,grid[row][col]->adj_count);
    if (grid[row][col]->adj_count > 0)
    {   
        printf("before set\n");
        SetNode *root=grid[row][col]->adj_set;
        printf("after set\n");
        recalculate_with_toposort(row, col);
    }
    // Trigger recalculation for dependent cells
}

void adding_removing_edge(int row,int col,const char *formula){
     // Step 2: Handle range queries (MIN, MAX, SUM, AVG)
    char function[6], range[14];
    if ((!(strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')')) &&
    sscanf(formula, "%[^()](%[^)])", function, range) == 2){
    
//  printf("%s\n",function);
//     printf("%s\n",range);
    int start_row, start_col, end_row, end_col;
    if (!(strcmp(function, "MIN") == 0 || strcmp(function, "MAX") == 0 ||
        strcmp(function, "SUM") == 0 || strcmp(function, "STDEV") == 0 ||
        strcmp(function, "AVG") == 0))
    {
        // end_time = clock();
        // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid = 1;
        return;
    }
    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        // end_time = clock();
        // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return;
    }
    if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
    {
        // end_time = clock();
        // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return;
    }
    
        // Remove old dependencies before adding new ones
    remove_old_dependencies(row, col);
    // printf("start row is %d\n",start_row);
    // printf("end row is %d\n",end_row);
    // Add edges from all range cells to the given cell
    for (int i = start_row; i <= end_row; i++)
    {
        for (int j = start_col; j <= end_col; j++)

        {
            // allocate_row(i);
            // allocate_col(j);
            // if (grid[i][j] == NULL)
            // {
            //     grid[i][j] = calloc(1, sizeof(Cell));
            // }
            add_dependency(i, j, row, col);
            // add_reverse_dependency(row, col, i, j);
        }
    }
}
else if (strncmp(formula, "SLEEP(", 6) == 0 && formula[strlen(formula) - 1] == ')')
{
    char sleep_param[7];
    strncpy(sleep_param, formula + 6, strlen(formula) - 7);
    sleep_param[strlen(formula) - 7] = '\0';

    int ref_row, ref_col;
    if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
    {
        // end_time = clock();
        // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid = 1;
        return;
    }
    if (ref_row >= rows || ref_col >= cols)
    {
        // end_time = clock();
        // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid = 1;
        return;
    }
    // allocate_row(ref_row);
    // allocate_col(ref_col);
    // if (grid[ref_row][ref_col] == NULL)
    // {
    //     grid[ref_row][ref_col] = calloc(1, sizeof(Cell));
    // }
    remove_old_dependencies(row, col);
    add_dependency(ref_row, ref_col, row, col);
}
else
{

    update_dependencies(row, col, formula);
}
}

void set_cell_formula(int row, int col, const char *formula)
{
    // printf("in set cell formula\n"); // DEBUG STATEMENT
    // allocate_row(row);
    // allocate_col(col);

    // if (grid[row][col] == NULL)
    // {
    //     grid[row][col] = calloc(1, sizeof(Cell));
    // }
    // printf("%s\n",formula);
    // grid[row][col]->is_error = false;
    // Step 1: Store old formula before modifying it
    char old_formula[1];
    old_formula[0]='\0';
    if (grid[row][col]->formula!=NULL){
    
    char old_formula[strlen(grid[row][col]->formula) + 1];

    strcpy(old_formula, grid[row][col]->formula);
    
}

    
    bool old_is_formula = grid[row][col]->is_formula;
    adding_removing_edge(row,col,formula);    
    grid[row][col]->is_formula = true;
    if (grid[row][col]->formula==NULL){
        grid[row][col]->formula = (char *)malloc(25*sizeof(char));}
    strcpy(grid[row][col]->formula, formula);
    // Step 4: Detect cycles in the affected subgraph using BFS cycle check
    if (bfs_cycle_check(row, col))
    {
        cycle_detected = 1;
        // Revert dependencies if a cycle is found

        adding_removing_edge(row,col,old_formula);

        grid[row][col]->is_formula = old_is_formula;
        free(grid[row][col]->formula);
        if (old_formula[0]=='\0'){grid[row][col]->formula=NULL;}
        else{
        grid[row][col]->formula = (char *)malloc(25*sizeof(char));
        strcpy(grid[row][col]->formula, old_formula);  }

        return;
    }

    // Step 5: Store new formula only after confirming no cycle
    // printf("formula is %s\n",formula);
    // printf("%ld\n",strlen(formula));
    if (grid[row][col]->formula==NULL){
    grid[row][col]->formula = (char *)malloc(25*sizeof(char));}
    strcpy(grid[row][col]->formula, formula);

    grid[row][col]->is_formula = true;

    // Step 6: Evaluate the formula and check for "ERR"
    grid[row][col]->value = evaluate_formula(row, col);
    if (grid[row][col]->is_error)
    {
        printf("DEBUG: Marking [%d, %d] as ERR due to evaluation failure.\n", row + 1, col + 1); // DEBUG STATEMENT
    }
    // int has_error = 0;
    // if (grid[row][col] && grid[row][col]->rev_adj_count > 0)
    // {
    //     for (int k = 0; k < grid[row][col]->rev_adj_count; k++)
    //     {
    //         int parent_row = grid[row][col]->rev_adj_list[k][0];
    //         int parent_col = grid[row][col]->rev_adj_list[k][1];

    //         if (grid[parent_row][parent_col] && grid[parent_row][parent_col]->is_error)
    //         {
    //             has_error = 1;
    //             break;
    //         }
    //     }
    // }

    // Step 6: Update value or mark as "ERR"
    // if (has_error)
    // {
    //     // printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1); // DEBUG STATEMENT
    //     grid[row][col]->is_error = true;
    // }

    // Step 7: Trigger recalculation if the formula has dependencies
    if (grid[row][col]->adj_count > 0)
    {
        recalculate_with_toposort(row, col);
    }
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
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return 0;
        }
        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            end_time = clock();
            sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid_range = 1;
            return 0;
        }
        if (strcmp(function, "MIN") == 0)
        {
            int ans = min_range(range);
            int ans = min_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "MAX") == 0)
        {
            int ans = max_range(range);
            int ans = max_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "SUM") == 0)
        {
            int ans = sum_range(range);
            int ans = sum_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "AVG") == 0)
        {
            long int ans = avg_range(range);
            long int ans = avg_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else if (strcmp(function, "STDEV") == 0)
        {
            long int ans = stddev_range(range);
            long int ans = stddev_range(range);
            if(err){
                grid[row][col]->is_error=true;
            }
            return ans;
        }
        else
        {
            invalid = 1;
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
            // end_time = clock();
            // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return 0;
        }
        if (ref_row >= rows || ref_col >= cols)
        {
            // end_time = clock();
            // sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
            invalid = 1;
            return 0;
        }
        if (grid[ref_row][ref_col]->is_error)
        {
            grid[row][col]->is_error = true;
            return 0;
        }
        int halt = 0;
        halt = (grid[ref_row][ref_col] != NULL) ? grid[ref_row][ref_col]->value : 0;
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
    // clock_t temp = clock();
    int result = 0, value = 0;
    char last_operator = '+'; // Default to addition if no operator found
    char *ptr = formula_copy;
    while (*ptr)
    {
        while (*ptr == ' ')
            ptr++; // Skip whitespace

        if (isalpha(*ptr))
        {
            char ref[10];
            int ref_row, ref_col, i = 0;

            while (isalpha(*ptr) || isdigit(*ptr))
            {
                ref[i++] = *ptr++;
            }
            ref[i] = '\0';
            if (!(parse_cell_reference(ref, &ref_row, &ref_col)))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return 0;
            }
            else
            {
                if (ref_row >= rows || ref_col >= cols)
                {
                    end_time = clock();
                    sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                    invalid = 1;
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
        // grid[row][col]->is_error = false;

        while (*ptr == ' ')
            ptr++; // Skip whitespace

        if (*ptr == '+' || *ptr == '-' || *ptr == '*' || *ptr == '/')
        {
            last_operator = *ptr;
            ptr++;
        }
    }
    // clock_t temp2 = clock();
    // printf("time taken for evaluating formula %f\n", (float)(temp2 - temp) / CLOCKS_PER_SEC);

    return result;
}

void handle_command(const char *command)
{
    char cell_ref[10],value_or_formula[25];
    int row, col;
    char operation[10], range[14], function[6];
    if (strcmp(command, "disable_output") == 0)
    {
        flag = 1;
        return;
    }
    else if (strcmp(command, "enable_output") == 0)
    {
        flag = 0;
        prev_flag = 1;
        return;
    }
    else if (strcmp(command, "w") == 0)
    {
        if (view_row > 0)
        {
            view_row -= VISIBLE_ROWS;
        }
        else
        {
            printf("(Already at the top)\n");
        }
        return;
    }
    else if (strcmp(command, "s") == 0)
    {
        if (view_row + VISIBLE_ROWS < rows)
        {
            view_row += VISIBLE_ROWS;
            // for (int i = view_row; i < view_row + VISIBLE_ROWS && i < rows; i++)
            // {
            //     allocate_row(i);
            // }
        }
        else
        {
            printf("(Already at the bottom)\n");
        }
        return;
    }
    else if (strcmp(command, "a") == 0)
    {
        if (view_col > 0)
        {
            view_col -= VISIBLE_COLS;
        }
        else
        {
            printf("(Already at the leftmost column)\n");
        }
        return;
    }
    else if (strcmp(command, "d") == 0)
    {
        if (view_col + VISIBLE_COLS < cols)
        {
            view_col += VISIBLE_COLS;
            // for (int i = view_col; i < view_col + VISIBLE_COLS && i < cols; i++)
            // {
            //     allocate_col(i);
            // }
        }
        else
        {
            printf("(Already at the rightmost column)\n");
        }
        return;
    }
    else if (strncmp(command, "scroll_to ", 10) == 0)
    {
        if (sscanf(command + 10, "%s", cell_ref) == 1)
        {
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (row >= rows || col >= cols)
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            view_row = row;
            view_col = col;
            if (view_row < rows)
            {
                // for (int i = view_row; i < view_row + VISIBLE_ROWS && i < rows; i++)
                // {
                //     allocate_row(i);
                // }
            }
            else
            {
                printf("(Already at the bottom)\n");
            }
            if (view_col < cols)
            {
                // for (int i = view_col; i < view_col + VISIBLE_COLS && i < cols; i++)
                // {
                //     allocate_col(i);
                // }
            }
            else
            {
                printf("(Already at the rightmost column)\n");
            }
        }
        else
        {
            invalid = 1;
        }
        return;
    }
    else if (strchr(command, '=') != NULL)
    {
        // value_or_formula = (char*) malloc((strlen(command) + 1) * sizeof(char)); // Buffer to hold the value or formula
        if (sscanf(command, "%[^=]=%s", cell_ref, value_or_formula) == 2)
        {
            int row, col;
            if (!parse_cell_reference(cell_ref, &row, &col))
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (row >= rows || col >= cols)
            {
                end_time = clock();
                sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                invalid = 1;
                return;
            }
            if (strncmp(value_or_formula, "SLEEP(", 6) == 0 && value_or_formula[strlen(value_or_formula) - 1] == ')')
            {
                char sleep_param[7]; // Buffer to hold the parameter inside SLEEP()
                strncpy(sleep_param, value_or_formula + 6, strlen(value_or_formula) - 7);
                sleep_param[strlen(value_or_formula) - 7] = '\0';     // Null-terminate the extracted value
                if (isdigit(sleep_param[0]) || sleep_param[0] == '-') // Direct number case
                {
                    int halt = atoi(sleep_param);
                    clock_t temp = clock();
                    while (1)
                    {
                        clock_t temp2 = clock();
                        if ((int)(temp2 - temp) / CLOCKS_PER_SEC >= halt)
                        {
                            break;
                        }
                    }
                    set_cell_value(row, col, atoi(sleep_param));
                }
                else // Cell reference case (e.g., SLEEP(B1))
                {
                    int ref_row, ref_col;
                    if (!parse_cell_reference(sleep_param, &ref_row, &ref_col))
                    {
                        end_time = clock();
                        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                        invalid = 1;
                        return;
                    }
                    if (ref_row > rows || ref_col > cols)
                    {
                        end_time = clock();
                        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
                        invalid = 1;
                        return;
                    }
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            else
            {
                // Step 2: Check if value_or_formula is a pure number
                int is_number = 1;
                for (int i = 0; value_or_formula[i] != '\0'; i++)
                {
                    if (!isdigit(value_or_formula[i]) && value_or_formula[i] != '-')
                    {
                        is_number = 0;
                        break;
                    }
                }

                if (is_number)
                {
                    // It's a pure number → Direct assignment
                    set_cell_value(row, col, atoi(value_or_formula));
                }
                else
                {
                    for (int i = 0; value_or_formula[i] != '\0'; i++)
                    {
                        if (!isupper(value_or_formula[i]) && !isdigit(value_or_formula[i]) &&
                            value_or_formula[i] != '+' && value_or_formula[i] != '-' &&
                            value_or_formula[i] != '*' && value_or_formula[i] != '/' && value_or_formula[i] != '(' && value_or_formula[i] != ')' && value_or_formula[i] != ':')
                        {
                            invalid = 1;
                            return;
                        }
                    }
                    // Step 3: Check if value_or_formula contains an operator (+, -, *, /)
                    if (strpbrk(value_or_formula, "+-*/") == NULL)
                    {
                        // No operator found → Convert to formula by adding "+ 0"
                        strcat(value_or_formula, " + 0");
                    }

                    // Step 4: Redirect to set_cell_formula
                    set_cell_formula(row, col, value_or_formula);
                }
            }
            return;
        }
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid = 1;
        return;
    }
    end_time = clock();
    sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
    unrecognise = 1;
    return;
}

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
            // if (grid[i][j] == NULL)
            // {
            //     printf("%4d", 0);
            // }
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

int parse_range(const char *range, int *start_row, int *start_col, int *end_row, int *end_col)
{
    char cell1[7], cell2[7];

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
            // printf("mkc");// DEBUG STATEMENT
            // allocate_row(i);
            // allocate_col(j);

            int cell_value = 0;
            if (grid[i][j]->is_error)
            {
                // printf("mkc");
                printf("DEBUG: Skipping ERR cell at [%d, %d]\n", i + 1, j + 1); // DEBUG STATEMENT
                printf("DEBUG: Skipping ERR cell at [%d, %d]\n", i + 1, j + 1); // DEBUG STATEMENT
                return false;
            }
            else
            {   
            {   
                cell_value = grid[i][j]->value;
            }
            if (*count == 0)
            {   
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
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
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
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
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
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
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
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if(compute_range_values(start_row, start_col, end_row, end_col, &min_value, &max_value, &sum, &count))
    {
        return (int)((count > 0) ? ((double)sum / count) : 0.0);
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
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
        return 0;
    }

    if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
    {
        end_time = clock();
        sleep_time = (float)(end_time - start_time) / CLOCKS_PER_SEC;
        invalid_range = 1;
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

    return (int)(sqrt(variance / count));
}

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
        // printf("before queue\n"); // DEBUG STATEMENT
        dequeue(queue, &row, &col);

        // 🚨 Check if grid[row][col] exists
        
        // printf("Processing cell [%d, %d]\n", row, col); // DEBUG STATEMENT
        grid[row][col]->is_error = false;


        // Step 5: Update value or mark as "ERR"
        // if (has_error)
        // {
        //     printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1);
        //     grid[row][col]->is_error = true;
        // }
        // else
        // {
            printf("DEBUG: Evaluating formula for [%d, %d]\n", row+1, col+1);
        // if (has_error)
        // {
        //     printf("DEBUG: Propagating ERR to [%d, %d]\n", row + 1, col + 1);
        //     grid[row][col]->is_error = true;
        // }
        // else
        // {
            printf("DEBUG: Evaluating formula for [%d, %d]\n", row+1, col+1);
            grid[row][col]->value = evaluate_formula(row, col);
        //     if (grid[row][col]->is_error)
        //     {
        //         has_error = true;
        //     }
        // }
        //     if (grid[row][col]->is_error)
        //     {
        //         has_error = true;
        //     }
        // }

        // Step 6: Process children using In-Order Traversal of `adj_set`
        // printf("before set in topo\n"); // DEBUG STATEMENT
        // printf("before set in topo\n"); // DEBUG STATEMENT
        SetNode *root = grid[row][col]->adj_set;
        if (root)
        {
            printf("Traversing adj_set for [%d, %d]\n", row+1, col+1);
            printf("Traversing adj_set for [%d, %d]\n", row+1, col+1);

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

void remove_old_dependencies(int row, int col)
{
    if (!grid[row][col] || !grid[row][col]->formula || !grid[row][col]->is_formula)
        return;

    // Allocate memory for formula copy dynamically
    // Allocate memory for formula copy dynamically
    char *formula_copy = (char *)malloc(strlen(grid[row][col]->formula) + 1);
    if (!formula_copy)
    {
        printf("Memory allocation failed for formula copy.\n");
        exit(1);
    }
    strcpy(formula_copy, grid[row][col]->formula);

    char function[10], range[20];

    // Handle Range-Based Functions like MIN, MAX, SUM, etc.
    if ((!(strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')) &&
        sscanf(formula_copy, "%[^()](%[^)])", function, range) == 2)
    {
        int start_row, start_col, end_row, end_col;

        // Check if function is valid
        if (!(strcmp(function, "MIN") == 0 || strcmp(function, "MAX") == 0 ||
              strcmp(function, "SUM") == 0 || strcmp(function, "STDEV") == 0 ||
              strcmp(function, "AVG") == 0))
        {
            free(formula_copy);
            return;
        }

        // Parse range and validate bounds
        if (!parse_range(range, &start_row, &start_col, &end_row, &end_col))
        {
            free(formula_copy);
            return;
        }

        if (start_row >= rows || start_col >= cols || end_row >= rows || end_col >= cols)
        {
            free(formula_copy);
            return;
        }

        // Remove dependencies from all range cells
        for (int i = start_row; i <= end_row; i++)
        {
            for (int j = start_col; j <= end_col; j++)
            {
                if (grid[i][j])
                {
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", i + 1, j + 1, row + 1, col + 1);
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", i + 1, j + 1, row + 1, col + 1);
                    grid[i][j]->adj_set = remove_node(grid[i][j]->adj_set, row, col);
                    grid[i][j]->adj_count--;
                }
            }
        }
    }
    // Handle `SLEEP()` Function
    else if (strncmp(formula_copy, "SLEEP(", 6) == 0 && formula_copy[strlen(formula_copy) - 1] == ')')
    {
        char sleep_param[10];
        strncpy(sleep_param, formula_copy + 6, strlen(formula_copy) - 7);
        sleep_param[strlen(formula_copy) - 7] = '\0';

        int ref_row, ref_col;
        if (!parse_cell_reference(sleep_param, &ref_row, &ref_col) || ref_row >= rows || ref_col >= cols)
        {
            free(formula_copy);
            return;
        }

        if (grid[ref_row][ref_col])
        {
            // printf("DEBUG: Removing edge [%d, %d] → [%d, %d] (SLEEP case)\n", ref_row + 1, ref_col + 1, row + 1, col + 1);
            // printf("DEBUG: Removing edge [%d, %d] → [%d, %d] (SLEEP case)\n", ref_row + 1, ref_col + 1, row + 1, col + 1);
            grid[ref_row][ref_col]->adj_set = remove_node(grid[ref_row][ref_col]->adj_set, row, col);
            grid[ref_row][ref_col]->adj_count--;
        }
    }
    // Handle Standard Formulas (e.g., A1+B2*C3)
    else
    {
        char *token = strtok(formula_copy, "+-*/");
        while (token)
        {
            int parent_row, parent_col;
            if (parse_cell_reference(token, &parent_row, &parent_col))
            {
                if (grid[parent_row][parent_col])
                {
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", parent_row + 1, parent_col + 1, row + 1, col + 1);
                    // printf("DEBUG: Removing edge [%d, %d] → [%d, %d]\n", parent_row + 1, parent_col + 1, row + 1, col + 1);
                    grid[parent_row][parent_col]->adj_set = remove_node(grid[parent_row][parent_col]->adj_set, row, col);
                    grid[parent_row][parent_col]->adj_count--;
                }
            }
            token = strtok(NULL, "+-*/");
        }
    }
    free_set(grid[row][col]->adj_set); // Free adj_set
    free_set(grid[row][col]->adj_set); // Free adj_set
    // Free dynamically allocated memory
    free(formula_copy);
}



void add_dependency(int from_row, int from_col, int to_row, int to_col)
{
    Cell *from_cell = grid[from_row][from_col];

    if (!find(from_cell->adj_set, to_row, to_col))  // Avoid duplicates
    {
        from_cell->adj_set = insert_into_set(from_cell->adj_set, to_row, to_col);
        from_cell->adj_count++;
        // printf("DEBUG: Added Edge from (%d,%d) to (%d,%d)\n",from_row+1,from_col+1,to_row+1,to_col+1);
        // printf("DEBUG: Added Edge from (%d,%d) to (%d,%d)\n",from_row+1,from_col+1,to_row+1,to_col+1);
    }
    
}


void update_dependencies(int row, int col, const char *formula)
{
    if (grid[row][col] == NULL)
        return;
    if (formula==NULL)
        {
            return;
        }
    // Step 1: Remove old dependencies
    if (grid[row][col]->is_formula)
    {
        remove_old_dependencies(row, col);
    }
    
    // Step 2: Parse new formula and add new dependencies
    char ref[10];
    int ref_row, ref_col;

    // Make a writable copy of formula
    char formula_copy[strlen(formula) + 1];
    strcpy(formula_copy, formula);

    char *token = strtok(formula_copy, "+-*/");
    while (token != NULL)
    {
        if (parse_cell_reference(token, &ref_row, &ref_col))
        {
            add_dependency(ref_row, ref_col, row, col);         // Adds to adj_list
        }
        token = strtok(NULL, "+-*/");
    }
}