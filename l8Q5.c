// Kth Smallest Element in a Sorted Matrix

#include <stdio.h>
#include <stdlib.h>

#define MAX 100005

// 1. Struct to hold the value and its coordinates in the matrix
typedef struct
{
    int val;
    int r; // row
    int c; // column
} Node;

Node heap[MAX];
int size = 0;

void swap(Node *a, Node *b)
{
    Node temp = *a;
    *a = *b;
    *b = temp;
}

// 2. Standard Bubble Up
void bubbleUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (heap[i].val < heap[parent].val)
        {
            swap(&heap[i], &heap[parent]);
            i = parent;
        }
        else
        {
            break;
        }
    }
}

// 3. Standard Bubble Down
void bubbleDown(int i)
{
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < size && heap[left].val < heap[smallest].val)
        {
            smallest = left;
        }
        if (right < size && heap[right].val < heap[smallest].val)
        {
            smallest = right;
        }

        if (smallest != i)
        {
            swap(&heap[i], &heap[smallest]);
            i = smallest;
        }
        else
        {
            break;
        }
    }
}

// 4. Standard Insert
void insert(int val, int r, int c)
{
    heap[size].val = val;
    heap[size].r = r;
    heap[size].c = c;

    bubbleUp(size);
    size++;
}

// 5. Standard Extract
Node extractMin()
{
    Node minNode = heap[0];
    heap[0] = heap[size - 1];
    size--;

    bubbleDown(0);
    return minNode;
}

// --- Main Logic ---
int main()
{
    int N;
    if (scanf("%d", &N) != 1)
        return 0;

    // int matrix[N][N]; // Can't use VLA in C17, so we'll use dynamic memory allocation
    int **matrix = (int **)malloc(N * sizeof(int *));
    for (int i = 0; i < N; i++)
    {
        matrix[i] = (int *)malloc(N * sizeof(int));
    }

    for (int i = 0; i < N; i++)
    {
        for (int j = 0; j < N; j++)
        {
            scanf("%d", &matrix[i][j]);
        }
    }

    int K;
    scanf("%d", &K);

    // Step A: Fill the heap with the first element of each row
    // Optimization: We only need at most K rows to start with!
    int limit = (N < K) ? N : K;
    for (int i = 0; i < limit; i++)
    {
        insert(matrix[i][0], i, 0); // Insert (value, row, col)
    }

    // Step B: Pop the minimum K times
    Node curr;
    while (K > 0 && size > 0)
    {
        curr = extractMin();

        // Advance to the next element in the SAME row
        if (curr.c + 1 < N)
        {
            insert(matrix[curr.r][curr.c + 1], curr.r, curr.c + 1);
        }

        K--;
    }

    // After popping K times, 'curr' holds the K-th smallest element
    printf("%d\n", curr.val);

    return 0;
}