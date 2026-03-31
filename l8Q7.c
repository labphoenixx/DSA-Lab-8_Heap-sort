// Multi-process Task scheduler using Max-Heap (addnal instruction)

#include <stdio.h>
#include <stdlib.h>

int *heap;
int size = 0;

// Standard swap helper
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// MAX-HEAP: Pushes a newly added element UP if it is BIGGER than its parent
void bubbleUp(int index)
{
    int parent = (index - 1) / 2;
    while (index > 0 && heap[parent] < heap[index])
    {
        swap(&heap[parent], &heap[index]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

// MAX-HEAP: Pushes a swapped element DOWN, swapping with its LARGEST child
void bubbleDown(int index)
{
    int largest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < size && heap[left] > heap[largest])
        largest = left;
    if (right < size && heap[right] > heap[largest])
        largest = right;

    if (largest != index)
    {
        swap(&heap[index], &heap[largest]);
        bubbleDown(largest); // Recursively push down
    }
}

// Standard insert
void insert(int value)
{
    heap[size] = value;
    bubbleUp(size);
    size++;
}

// Extract the maximum element (the top of the heap)
int extractMax()
{
    int max = heap[0];
    heap[0] = heap[size - 1]; // Move the last element to the top
    size--;
    bubbleDown(0); // Push it down to its correct spot
    return max;
}

int main()
{
    int N, K;

    // 1. Read N
    if (scanf("%d", &N) != 1)
        return 0;

    // Create a Max-Heap large enough to hold all N elements
    heap = (int *)malloc(N * sizeof(int));

    // 2. Read the N elements and insert ALL of them into the Max-Heap
    int val;
    for (int i = 0; i < N; i++)
    {
        scanf("%d", &val);
        insert(val);
    }

    // 3. Read K
    scanf("%d", &K);

    int ans;

    // 4. Pop the Max-Heap K times
    for (int i = 0; i < K; i++)
    {
        ans = extractMax();
    }

    // 5. The K-th popped element is our answer!
    printf("%d\n", ans);

    // Clean up memory
    free(heap);

    return 0;
}