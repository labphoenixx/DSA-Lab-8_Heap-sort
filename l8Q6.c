// Special Number

/* Uses similar functions to the previous questions so it's easier to remember and understand.
At least that's what I feel. */

#include <stdio.h>
#include <stdlib.h>

// A size of 2000 is more than enough since N <= 192
// (we add 3 elements per iteration: 192 * 3 = 576 max)
#define MAX_SIZE 2000

long long heap[MAX_SIZE];
int size = 0;

// Helper function to swap two elements
void swap(long long *a, long long *b)
{
    long long temp = *a;
    *a = *b;
    *b = temp;
}

// Moves a newly added element UP to maintain Min-Heap property
void bubbleUp(int i)
{
    int parent = (i - 1) / 2;
    while (i > 0 && heap[i] < heap[parent])
    {
        swap(&heap[parent], &heap[i]);
        i = parent;
        parent = (i - 1) / 2;
    }
}

// Moves a swapped element DOWN to maintain Min-Heap property
void bubbleDown(int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left] < heap[smallest])
        smallest = left;
    if (right < size && heap[right] < heap[smallest])
        smallest = right;

    if (smallest != i)
    {
        swap(&heap[i], &heap[smallest]);
        bubbleDown(smallest); // Recursively push down
    }
}

// Standard insert
void insert(long long value)
{
    heap[size] = value;
    bubbleUp(size);
    size++;
}

// Standard extract min
long long extractMin()
{
    long long min = heap[0];
    heap[0] = heap[size - 1]; // Move the last element to the top
    size--;
    bubbleDown(0); // Push it down to its correct spot
    return min;
}

int main()
{
    int n;
    if (scanf("%d", &n) != 1)
        return 0;

    // 1. Seed the heap with the first prime factors
    insert(2);
    insert(5);
    insert(7);

    long long current = 0;

    // 2. Extract the minimum N times
    for (int i = 0; i < n; i++)
    {
        current = extractMin();

        // 3. The Duplicate Trick:
        // If the new top of the heap is the exact same number we just popped,
        // pop it again to throw it away.
        while (size > 0 && heap[0] == current)
        {
            extractMin();
        }

        // 4. Multiply by 2, 5, 7 and add to heap (as the hint suggests!)
        insert(current * 2);
        insert(current * 5);
        insert(current * 7);
    }

    // The Nth popped element is our answer
    printf("%lld\n", current);

    return 0;
}