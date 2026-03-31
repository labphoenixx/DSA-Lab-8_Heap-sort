#include <stdio.h>
#include <stdlib.h>

// Structure to store a pair and the index of the element from the second array
typedef struct
{
    int u;    // Element from Array 1
    int v;    // Element from Array 2
    int vIdx; // Index of v in Array 2 (used to find the next candidate)
    int sum;  // u + v
} Pair;

// Function to swap two Pair structures
void swap(Pair *a, Pair *b)
{
    Pair temp = *a;
    *a = *b;
    *b = temp;
}

// Moves a pair down the heap to maintain the Min-Heap property based on sum
void minHeapify(Pair heap[], int size, int i)
{
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < size && heap[left].sum < heap[smallest].sum)
        smallest = left;
    if (right < size && heap[right].sum < heap[smallest].sum)
        smallest = right;

    if (smallest != i)
    {
        swap(&heap[i], &heap[smallest]);
        minHeapify(heap, size, smallest);
    }
}
// Standard bubble-up for inserting into the heap
void bubbleUp(Pair heap[], int idx)
{
    while (idx > 0 && heap[(idx - 1) / 2].sum > heap[idx].sum)
    {
        swap(&heap[idx], &heap[(idx - 1) / 2]);
        idx = (idx - 1) / 2;
    }
}
int main()
{
    int n1, n2, k;
    scanf("%d %d", &n1, &n2);
    int arr1[n1];
    for (int i = 0; i < n1; i++)
        scanf("%d", &arr1[i]);

    int arr2[n2];
    for (int i = 0; i < n2; i++)
        scanf("%d", &arr2[i]);

    // Read the number of pairs requested
    scanf("%d", &k);
    // Initial heap: we only need to store at most n1 pairs initially
    // We store (arr1[i], arr2[0]) for all i up to K or n1 , whichever is smaller we store up to that
    int heapCap = (n1 < k) ? n1 : k;
    Pair heap[heapCap];
    int heapSize = 0;

    for (int i = 0; i < heapCap; i++)
    {
        //(u,v) stores the actual elements not the indices
        heap[heapSize].u = arr1[i];
        heap[heapSize].v = arr2[0];
        heap[heapSize].vIdx = 0;
        heap[heapSize].sum = arr1[i] + arr2[0];
        heapSize++;
        bubbleUp(heap, heapSize - 1);
    }

    // extract K pairs
    for (int i = 0; i < k && heapSize > 0; i++)
    {
        Pair current = heap[0];
        printf("%d %d\n", current.u, current.v);
        // if there's a next element in arr2 for current u, we'll replace root with that
        if (current.vIdx + 1 < n2)
        {
            heap[0].u = current.u;
            heap[0].v = arr2[current.vIdx + 1];
            heap[0].vIdx = current.vIdx + 1;
            heap[0].sum = heap[0].u + heap[0].v;
            minHeapify(heap, heapSize, 0);
        }
        else
        {
            // otherwise replace root with last element and shrink heap
            heap[0] = heap[heapSize - 1];
            heapSize--;
            minHeapify(heap, heapSize, 0);
        }
    }
    return 0;
}