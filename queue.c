#include "queue.h"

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
        // printf("Queue is empty!\n"); //DEBUG STATEMENT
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