#pragma once

#include "globals.h"

ArrayQueue *create_queue(int capacity);
bool is_empty(ArrayQueue *queue);
bool is_full(ArrayQueue *queue);
void enqueue(ArrayQueue *queue, int row, int col);
void dequeue(ArrayQueue *queue, int *row, int *col);
void free_queue(ArrayQueue *queue);