#include "globals.h"
#include "queue.h"

ArrayQueue *create_queue(int capacity)
{
    ArrayQueue *queue = (ArrayQueue *)malloc(sizeof(ArrayQueue));
    queue->data = (int **)malloc(capacity * sizeof(int *));

    for (int i = 0; i < capacity; i++)
    {
        queue->data[i] = (int *)malloc(2 * sizeof(int)); // Store (row, col)
    }

    queue->size = 0;
    queue->front = 0;
    queue->rear = 0;
    queue->capacity = capacity;
    return queue;
}

// Function to check if queue is empty
bool is_empty(ArrayQueue *queue)
{
    return queue->size == 0;
}

// Function to check if queue is full
bool is_full(ArrayQueue *queue)
{
    return queue->size == queue->capacity;
}

// Function to enqueue an element (row, col)
void enqueue(ArrayQueue *queue, int row, int col)
{
    if (is_full(queue))
    {
        printf("Queue is full!\n");
        exit(EXIT_FAILURE);
    }

    queue->data[queue->rear][0] = row;
    queue->data[queue->rear][1] = col;
    queue->rear = (queue->rear + 1) % queue->capacity;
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
    queue->front = (queue->front + 1) % queue->capacity;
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