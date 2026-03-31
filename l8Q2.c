// Minimum Cost to Connect Ropes

#include <stdio.h>

#define MAX_K 100005

// 1) Min-heap and size initialization
int heap[MAX_K];
int size = 0;

// Same steps 2,3 and 4 as in l8Q1.c
// helper swap function:
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// 2) Bubble up (used when adding a new element to the heap)
void bubbleUp(int i)
{
    while (i > 0)
    {
        int parent = (i - 1) / 2;

        if (heap[i] < heap[parent])
        {
            swap(&heap[i], &heap[parent]);
            i = parent;
        }
        else
        {
            break;
        } // cuz heap prop is satisfied
    }
}

// 3) Bubble down (used when replacing the root with the last element)
void bubbleDown(int i)
{
    while (1)
    {
        // children and node:
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int smallest = i;

        if (left < size && heap[left] < heap[smallest])
        {
            smallest = left;
        }

        if (right < size && heap[right] < heap[smallest])
        {
            smallest = right;
        }

        // Swap if current node ain't smallest or else swap makes no sense
        if (smallest != i)
        {
            swap(&heap[i], &heap[smallest]);
            bubbleDown(smallest); // cuz we swapped the current node with the smallest child, we need to continue bubbling down from the position of the smallest child to ensure the min-heap property is maintained throughout the heap
        }

        // Don't forget
        else
        {
            break;
        }
    }
}

// 4) insert (modified Q1 cuz we don't have the condition of atmost K)
void insert(int val)
{
    heap[size] = val;
    bubbleUp(size);
    size++;
}

// 5) Extract min and replace it with the last element, then bubble down to maintain the min-heap property
int extractMin()
{
    int minVal = heap[0];
    // Move the last element to the root and reduce the size of the heap
    heap[0] = heap[size - 1];
    size--;

    // Restore heap property by bubbling down
    bubbleDown(0);
    return minVal;
}

// Main logic:
// Idea: Keep a total_cost var to keep track of the cost and to minimise the cost we'll extract 2 min elements and add their values till 1 ele is left

int main()
{
    int N;
    scanf("%d", &N);

    for (int i = 0; i < N; i++)
    {
        int val;
        scanf("%d", &val);
        insert(val);
    }

    int total_cost = 0;

    // Loop till size is 1
    while (size > 1)
    {
        int rope1 = extractMin();
        int rope2 = extractMin();

        int combined_rope = rope1 + rope2;
        total_cost += combined_rope;

        insert(combined_rope);
    }

    printf("%d\n", total_cost);

    return 0;
}
