// Find K Pairs with Smallest Sums

// Similar logic only

// Min heap all funcs ASSEMBLE!!!

#include <stdio.h>
#include <stdlib.h>

#define MAX_K 100005

// 1) Min heap but with structure
typedef struct
{
    int sum;
    int i;
    int j;
} Pair;

Pair heap[MAX_K];
int size = 0;

// helper swap function:
void swap(Pair *a, Pair *b)
{
    Pair temp = *a;
    *a = *b;
    *b = temp;
}

// 2) Bubble Up (same as Q1,2)
void bubbleUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (heap[i].sum < heap[parent].sum)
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

// 3) Bubble down (same as Q1,2)
void bubbleDown(int i)
{
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        // ifnd smallest of current node and its children
        if (left < size && heap[left].sum < heap[smallest].sum)
        {
            smallest = left;
        }

        if (right < size && heap[right].sum < heap[smallest].sum)
        {
            smallest = right;
        }

        // If smallest changed from i: swap
        if (smallest != i)
        {
            swap(&heap[smallest], &heap[i]);
            i = smallest; // Go down
        }

        else
        {
            break;
        }
    }
}

// 4) insert into min heap
void insert(int sum, int i, int j)
{
    heap[size].sum = sum;
    heap[size].i = i;
    heap[size].j = j;

    bubbleUp(size);
    size++;
}

// 5) extract min from min heap
Pair extractMin()
{
    Pair minPair = heap[0];
    heap[0] = heap[size - 1];
    size--;

    bubbleDown(0);
    return minPair;
}

// Main logic starts
int main()
{
    int N1, N2, K;
    scanf("%d %d", &N1, &N2);

    // store in a temp array
    int *arr1 = (int *)malloc(N1 * sizeof(int));
    int *arr2 = (int *)malloc(N2 * sizeof(int));

    for (int i = 0; i < N1; i++)
    {
        scanf("%d", &arr1[i]);
    }
    for (int i = 0; i < N2; i++)
    {
        scanf("%d", &arr2[i]);
    }

    scanf("%d", &K);

    // 2 step process:
    // 1) Insert the first K pairs (arr1[i], arr2[0]) into the min heap
    //(Since we need atmost K pairs, we only consider the first K elements of arr1 and pair them with the first element of arr2 to get the smallest sums)
    int lim = (N1 < K) ? N1 : K; // cuz if N1<K, we can only form N1 pairs with arr2[0]
    for (int i = 0; i < lim; i++)
    {
        insert(arr1[i] + arr2[0], i, 0);
    }

    // Pop the min heap K times to get the K pairs with the smallest sums
    while (K > 0 && size > 0)
    {
        Pair curr = extractMin();

        // print the actual value using the indices we've saved in the heap
        printf("%d %d\n", arr1[curr.i], arr2[curr.j]);

        // Move only the 2nd array's index for this pairing
        if (curr.j + 1 < N2)
        {
            insert(arr1[curr.i] + arr2[curr.j + 1], curr.i, curr.j + 1);
        }

        K--;
    }

    return 0;
}