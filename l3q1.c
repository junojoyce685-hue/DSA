#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void insertionSort(int arr[], int n, int *comparisons) {
    *comparisons = 0;
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;

        // Count comparisons inside while loop
        while (j >= 0) {
            (*comparisons)++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

int main() {
    int n;
    printf("Enter the number of random integers to generate: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input for number of integers.\n");
        return 1;
    }

    int *arr = (int *)malloc(sizeof(int) * n);
    if (arr == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    // Seed random number generator
    srand(time(NULL));

    // Generate n random integers between 1 and 1000 and display them
    printf("\nGenerated random integers:\n");
    for (int i = 0; i < n; i++) {
        arr[i] = (rand() % 1000) + 1;
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Sort using insertion sort and count comparisons
    int comparisons = 0;
    insertionSort(arr, n, &comparisons);

    // Detect whether it was best-case or worst-case
    // Best-case: array already sorted (minimal comparisons = n-1)
    // Worst-case: array sorted in descending order (max comparisons = n*(n-1)/2)
    // Since we track comparisons dynamically, compare to these bounds:

    int min_comparisons = n - 1;                 // best case comparisons
    int max_comparisons = n * (n - 1) / 2;       // worst case comparisons

    printf("\nNumber of comparisons during insertion sort: %d\n", comparisons);
    if (comparisons == min_comparisons) {
        printf("Input was the best-case scenario (already sorted).\n");
    } else if (comparisons == max_comparisons) {
        printf("Input was the worst-case scenario (sorted in descending order).\n");
    } else {
        printf("Input was an average/mixed-case scenario.\n");
    }

    // Display sorted array
    printf("\nSorted array:\n");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    // Save sorted array to file
    FILE *outFile = fopen("sorted_output.txt", "w");
    if (outFile == NULL) {
        perror("Error opening file to write sorted array");
        free(arr);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        fprintf(outFile, "%d\n", arr[i]);
    }

    fclose(outFile);
    printf("\nSorted array saved to sorted_output.txt\n");

    free(arr);
    return 0;
}

