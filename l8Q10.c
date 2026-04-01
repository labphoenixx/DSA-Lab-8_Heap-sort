// Smallest range covering elements from K lists

#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

// --- 1. DATA STRUCTURES ---
// Node to store the value, which list it came from, and its index in that list
typedef struct
{
    int val;
    int list_idx;
    int elem_idx;
} Node;

Node *heap;
int heap_size = 0;

// --- 2. STRICT MIN-HEAP FUNCTIONS ---
void swap(Node *a, Node *b)
{
    Node temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleUp(int idx)
{
    int parent = (idx - 1) / 2;
    // Keep swapping with parent as long as current node is smaller
    while (idx > 0 && heap[parent].val > heap[idx].val)
    {
        swap(&heap[parent], &heap[idx]);
        idx = parent;
        parent = (idx - 1) / 2;
    }
}

void bubbleDown(int idx)
{
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap_size && heap[left].val < heap[smallest].val)
        smallest = left;
    if (right < heap_size && heap[right].val < heap[smallest].val)
        smallest = right;

    if (smallest != idx)
    {
        swap(&heap[idx], &heap[smallest]);
        bubbleDown(smallest); // Recursively fix the affected sub-tree
    }
}

void insert(Node n)
{
    heap[heap_size] = n;
    bubbleUp(heap_size);
    heap_size++;
}

Node extractMin()
{
    Node minNode = heap[0];
    heap[0] = heap[heap_size - 1]; // Move last element to root
    heap_size--;
    bubbleDown(0); // Restore heap property
    return minNode;
}

// --- 3. MAIN LOGIC ---
int main()
{
    int K;
    if (scanf("%d", &K) != 1)
        return 0;

    // Dynamically allocate a 2D array for the lists and a 1D array for their sizes
    int **lists = (int **)malloc(K * sizeof(int *));
    int *sizes = (int *)malloc(K * sizeof(int));
    heap = (Node *)malloc(K * sizeof(Node));
    heap_size = 0;

    int current_max = INT_MIN;

    // Read input and initialize the heap with the first element of each list
    for (int i = 0; i < K; i++)
    {
        scanf("%d", &sizes[i]);
        lists[i] = (int *)malloc(sizes[i] * sizeof(int));

        for (int j = 0; j < sizes[i]; j++)
        {
            scanf("%d", &lists[i][j]);
        }

        // Prepare the first node of this list
        Node n;
        n.val = lists[i][0];
        n.list_idx = i;
        n.elem_idx = 0;
        insert(n);

        // Keep track of the maximum value currently inside the heap
        if (lists[i][0] > current_max)
        {
            current_max = lists[i][0];
        }
    }

    // Initialize our best range to infinity
    int best_start = 0;
    int best_end = INT_MAX;

    // Process the lists
    while (1)
    {
        // The minimum element dictates the start of our current valid range
        Node minNode = extractMin();

        // 1. Check if the current range is smaller than the best known range
        // 2. Or if it's the same size, but starts with a smaller number
        long long current_range = (long long)current_max - minNode.val;
        long long best_range = (long long)best_end - best_start;

        if (current_range < best_range || (current_range == best_range && minNode.val < best_start))
        {
            best_start = minNode.val;
            best_end = current_max;
        }

        // Move to the next element in the list that the minNode came from
        int next_idx = minNode.elem_idx + 1;
        int l_idx = minNode.list_idx;

        // If the list still has elements, insert the next one into the heap
        if (next_idx < sizes[l_idx])
        {
            int next_val = lists[l_idx][next_idx];

            Node nextNode;
            nextNode.val = next_val;
            nextNode.list_idx = l_idx;
            nextNode.elem_idx = next_idx;
            insert(nextNode);

            // Update current_max if the newly inserted element is larger
            if (next_val > current_max)
            {
                current_max = next_val;
            }
        }
        else
        {
            // One of the lists is completely exhausted.
            // We can no longer form a valid range that covers ALL lists.
            break;
        }
    }

    // Output the final optimal range
    printf("%d %d\n", best_start, best_end);

    // Free all allocated memory
    for (int i = 0; i < K; i++)
    {
        free(lists[i]);
    }
    free(lists);
    free(sizes);
    free(heap);

    return 0;
}