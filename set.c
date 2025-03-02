#include "set.h"
#include "globals.h"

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