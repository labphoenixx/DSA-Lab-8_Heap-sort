// Median Finder in a Dynamic Stream

// Principle idea: to shorten the code (that matters a lot to me)
// If you simply multiply numbers by -1 before pushing them into a Max-Heap, it behaves exactly like a Min-Heap.
// So, I'm gonna define functions acc to a max-heap but I'll be pushing negative values to get the min-heap behaviour.
// This way I can reuse the same code for both heaps and avoid writing separate functions for min and max heaps.

// Also:
/* 1. Max-Heap (stores the smaller half of the numbers).

   2. Min-Heap (stores the larger half of the numbers). */

#include <stdio.h>

#define MAX_K 100005

// 1) 2 heaps:
int maxHeap[MAX_K]; // for smaller half
int maxSize = 0;

int minHeap[MAX_K]; // for larger half
int minSize = 0;

// helper swap function:
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 2) Bubble up but for Max-heap
void bubbleUp(int heap[], int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (heap[i] > heap[parent])
        {
            swap(&heap[i], &heap[parent]);
            i = parent;
        }
        else
        {
            break; // cuz heap prop is satisfied
        }
    }
}

// 3) Bubble down for Max-heap
void bubbleDown(int heap[], int size, int i)
{
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int largest = i;

        // Find the largest among the current node and its children (left and right)
        if (left < size && heap[left] > heap[largest])
        {
            largest = left;
        }

        if (right < size && heap[right] > heap[largest])
        {
            largest = right;
        }

        // swap only if largest ain't current node
        if (largest != i)
        {
            swap(&heap[i], &heap[largest]);
            i = largest;
        }

        else
        {
            break;
        }
    }
}

// 4) Insert into Max-heap
// similar to l8Q2.c but we'll put var heap and size cuz we're using the same for both of them
void insert(int heap[], int *size, int val)
{
    heap[*size] = val;
    bubbleUp(heap, *size);
    (*size)++;
}

// 5) Extract max from Max-heap
int extractMax(int heap[], int *size)
{
    int val_needed = heap[0];

    heap[0] = heap[*size - 1];
    (*size)--;

    bubbleDown(heap, *size, 0);

    return val_needed;
}

// Main logic:
int main()
{

    int N;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
    {
        int val;
        scanf("%d", &val);

        // Insert on left side first (max heap)
        insert(maxHeap, &maxSize, val);

        // Insert into min heap (take from left to right)[to balance the heaps]
        int largest = extractMax(maxHeap, &maxSize);
        // insert -ve of largest
        insert(minHeap, &minSize, -largest);

        // Balance the heaps if needed
        if (minSize > maxSize)
        {
            int smallest = extractMax(minHeap, &minSize);
            // This value's gonna be -ve. in max heap add +ve value so take -ve of this
            insert(maxHeap, &maxSize, -smallest);
        }

        // Now we have the 2 heaps balanced. The median is the top of the max heap (left side) cuz it has the smaller half of the numbers and in case of odd number of elements, it has one extra element which is the median
        if (maxSize > minSize)
        {
            printf("%.1f ", (float)maxHeap[0]);
        }

        else
        {
            float median = (maxHeap[0] - minHeap[0]) / 2.0;
            printf("%.1f ", median);
        }
    }
    printf("\n");

    return 0;
}
