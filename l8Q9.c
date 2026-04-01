// Galactic Bounty Hunter

#include <stdio.h>
#include <stdlib.h>

// Structure to hold a mission
typedef struct
{
    int deadline;
    int reward;
} Mission;

// --- 1. MIN-HEAP IMPLEMENTATION ---
int *heap;
int heap_size = 0;

void swap_int(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleUp(int index)
{
    int parent = (index - 1) / 2;
    while (index > 0 && heap[parent] > heap[index])
    {
        swap_int(&heap[parent], &heap[index]);
        index = parent;
        parent = (index - 1) / 2;
    }
}

void bubbleDown(int index)
{
    int smallest = index;
    int left = 2 * index + 1;
    int right = 2 * index + 2;

    if (left < heap_size && heap[left] < heap[smallest])
        smallest = left;
    if (right < heap_size && heap[right] < heap[smallest])
        smallest = right;

    if (smallest != index)
    {
        swap_int(&heap[index], &heap[smallest]);
        bubbleDown(smallest);
    }
}

// Basic Operation: Insert
void insert(int reward)
{
    heap[heap_size] = reward;
    bubbleUp(heap_size);
    heap_size++;
}

// Basic Operation: Delete (Extract Min)
int extractMin()
{
    if (heap_size <= 0)
        return -1;
    int min_val = heap[0];
    heap[0] = heap[heap_size - 1]; // Move last element to root
    heap_size--;
    bubbleDown(0); // Restore heap property
    return min_val;
}

// --- 2. MANUAL QUICKSORT IMPLEMENTATION ---
void swap_mission(Mission *a, Mission *b)
{
    Mission temp = *a;
    *a = *b;
    *b = temp;
}

// Partition function for QuickSort based on Deadlines
int partition(Mission arr[], int low, int high)
{
    int pivot = arr[high].deadline; // Pivot is the deadline of the last element
    int i = (low - 1);

    for (int j = low; j <= high - 1; j++)
    {
        // If current mission's deadline is smaller than the pivot
        if (arr[j].deadline < pivot)
        {
            i++;
            swap_mission(&arr[i], &arr[j]);
        }
    }
    swap_mission(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// The main QuickSort function
void quickSort(Mission arr[], int low, int high)
{
    if (low < high)
    {
        int pi = partition(arr, low, high);

        // Separately sort elements before and after partition
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// --- 3. MAIN LOGIC ---
int main()
{
    int N;

    // Read the number of missions
    if (scanf("%d", &N) != 1)
        return 0;

    // Allocate memory for missions and the Min-Heap
    Mission *missions = (Mission *)malloc(N * sizeof(Mission));
    heap = (int *)malloc(N * sizeof(int));

    // Read all missions
    for (int i = 0; i < N; i++)
    {
        scanf("%d %d", &missions[i].deadline, &missions[i].reward);
    }

    // Sort missions manually by deadline (Ascending)
    quickSort(missions, 0, N - 1);

    // Process each mission
    for (int i = 0; i < N; i++)
    {
        // If we have time before the deadline, just insert it
        if (heap_size < missions[i].deadline)
        {
            insert(missions[i].reward);
        }
        // If we are out of time, check if the current mission pays more than our lowest
        else if (heap_size == missions[i].deadline && heap_size > 0)
        {
            if (missions[i].reward > heap[0])
            {
                extractMin();               // Delete the lowest-paying scheduled mission
                insert(missions[i].reward); // Insert the new, higher-paying mission
            }
        }
    }

    // Sum up the rewards of all scheduled missions sitting in our heap
    long long total_reward = 0;
    for (int i = 0; i < heap_size; i++)
    {
        total_reward += heap[i];
    }

    // Print result and clean up
    printf("%lld\n", total_reward);

    free(missions);
    free(heap);

    return 0;
}