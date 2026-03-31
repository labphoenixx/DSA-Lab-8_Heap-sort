// The K-th Largest Element in a Stream

// Have to use min-heap

#include <stdio.h>

#define MAX_K 100005

// 1) Min-heap and size initialization
int heap[MAX_K];
int size = 0;

// helper function to swap two elements in the heap
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 2) Bubble up the last element to maintain the min-heap property
// Parent'll be in the middle of i (current idx) thus-> parent idx = (i-1)/2
void bubbleUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (heap[i] < heap[parent])
        {
            swap(&heap[i], &heap[parent]);
            // update i to parent
            i = parent;
        }
        else
        {
            break;
        } // cuz heap prop is satisfied
    }
}

// 3) Bubble down (used when replacing the root with the last element) to maintain the min-heap property
// Children nodes are at 2*i + 1 (left) and 2*i + 2 (right)
void bubbleDown(int i)
{
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        // Find the smallest among the current node and its children (left and right)
        if (left < size && heap[left] < heap[smallest])
        {
            smallest = left;
        }

        if (right < size && heap[right] < heap[smallest])
        {
            smallest = right;
        }

        // If the smallest isn't the current node then swap and continue bubbling down
        if (smallest != i)
        {
            swap(&heap[i], &heap[smallest]);
            i = smallest;
        }

        // imp break condn
        else
        {
            break;
        }
    }
}

// 4) Add a new value to the heap and maintain the size of K
void insert(int val, int K)
{
    if (size < K)
    {
        heap[size] = val;
        bubbleUp(size);
        size++;
        // cuz heap has <K elements, it's straightforward. Just add the value and bubble up to maintain the min-heap property
    }
    else if (val > heap[0])
    {
        // If the new value is greater than the smallest (root of the min-heap), replace the root with the new value and bubble down to maintain the min-heap property
        heap[0] = val;
        bubbleDown(0);
    }
    // if val< heap[0]: ignore it since it's not among the K largest elements
}

// 5) Main function

int main()
{
    int N, K;
    scanf("%d %d", &K, &N);

    for (int i = 0; i < N; i++)
    {
        int val;
        scanf("%d", &val);

        insert(val, K);

        // If we haven't seen K elements yet then print -1
        if (size < K)
        {
            printf("-1 ");
        }
        else
        {
            // Otherwise, the root of the min-heap is the K-th largest element
            printf("%d ", heap[0]);
        }
    }
    printf("\n");

    return 0;
}
