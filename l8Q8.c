// Excavation Site Reservoir

// comparatively small code.

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Structure to hold coordinates and height for our Min-Heap
typedef struct
{
    int row;
    int col;
    int height;
} Cell;

Cell *heap;
int heap_size = 0;

// Standard Min-Heap swap
void swap(Cell *a, Cell *b)
{
    Cell temp = *a;
    *a = *b;
    *b = temp;
}

// Push a cell UP to maintain Min-Heap property based on height
void bubbleUp(int index)
{
    int parent = (index - 1) / 2;
    while (index > 0 && heap[parent].height > heap[index].height)
    {
        swap(&heap[parent], &heap[index]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

// Push a cell DOWN to maintain Min-Heap property based on height
void bubbleDown(int index)
{
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap_size && heap[left].height < heap[smallest].height)
        smallest = left;
    if (right < heap_size && heap[right].height < heap[smallest].height)
        smallest = right;

    if (smallest != index)
    {
        swap(&heap[index], &heap[smallest]);
        bubbleDown(smallest);
    }
}

// Insert cell into Min-Heap
void push(int r, int c, int h)
{
    heap[heap_size].row = r;
    heap[heap_size].col = c;
    heap[heap_size].height = h;
    bubbleUp(heap_size);
    heap_size++;
}

// Extract minimum height cell from Min-Heap
Cell pop()
{
    Cell min_cell = heap[0];
    heap[0] = heap[heap_size - 1];
    heap_size--;
    bubbleDown(0);
    return min_cell;
}

// Utility to find maximum of two integers
int max(int a, int b)
{
    return (a > b) ? a : b;
}

int main()
{
    int R, C;

    // 1. Read Rows and Columns
    if (scanf("%d %d", &R, &C) != 2)
        return 0;

    // If the grid is smaller than 3x3, it can't trap any water
    if (R < 3 || C < 3)
    {
        printf("0\n");
        return 0;
    }

    // 2. Allocate memory for the 2D grid and a visited array
    int **grid = (int **)malloc(R * sizeof(int *));
    bool **visited = (bool **)malloc(R * sizeof(bool *));
    for (int i = 0; i < R; i++)
    {
        grid[i] = (int *)malloc(C * sizeof(int));
        visited[i] = (bool *)calloc(C, sizeof(bool)); // calloc initializes to false
    }

    // 3. Allocate memory for Min-Heap (max possible size is R * C)
    heap = (Cell *)malloc(R * C * sizeof(Cell));

    // 4. Read grid inputs AND push boundary cells into Min-Heap
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            scanf("%d", &grid[i][j]);

            // If it's on the edge, push to heap and mark visited
            if (i == 0 || i == R - 1 || j == 0 || j == C - 1)
            {
                push(i, j, grid[i][j]);
                visited[i][j] = true;
            }
        }
    }

    // Direction arrays for moving Up, Down, Left, Right
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    int total_water = 0;

    // 5. Process the Min-Heap
    while (heap_size > 0)
    {
        Cell current = pop();

        // Check all 4 neighbors
        for (int i = 0; i < 4; i++)
        {
            int nr = current.row + dr[i];
            int nc = current.col + dc[i];

            // If neighbor is within bounds and hasn't been visited
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && !visited[nr][nc])
            {
                visited[nr][nc] = true;

                // If neighbor is shorter, it traps water!
                if (grid[nr][nc] < current.height)
                {
                    total_water += (current.height - grid[nr][nc]);
                }

                // Push neighbor into heap.
                // The new boundary height is the max of the current water level and the neighbor's actual height.
                push(nr, nc, max(current.height, grid[nr][nc]));
            }
        }
    }

    // 6. Print result
    printf("%d\n", total_water);

    // 7. Clean up memory
    for (int i = 0; i < R; i++)
    {
        free(grid[i]);
        free(visited[i]);
    }
    free(grid);
    free(visited);
    free(heap);

    return 0;
}