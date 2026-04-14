#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

int main() {
    int arr[MAX_SIZE];
    int n, i, j;
    int totalDuplicates = 0;
    int maxCount = 0, mostRepeatingElement;
    int *visited;  // to mark if element already counted

    // Get number of elements from user
    printf("Enter how many numbers you want to read from file: ");
    scanf("%d", &n);

    FILE *fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    // Read n numbers from file into array
    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &arr[i]) != 1) {
            printf("Error: Not enough elements in the file!\n");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    // Print the content of array
    printf("The content of the array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    visited = (int*)calloc(n, sizeof(int)); // initialize all to 0

    for (i = 0; i < n; i++) {
        if (visited[i])
            continue; // already processed

        int count = 1; // current element count itself

        for (j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) {
                visited[j] = 1; // mark duplicate as visited
                count++;
            }
        }
        if (count > 1) {
            totalDuplicates++; // count this element as duplicate
            if (count > maxCount) {
                maxCount = count;
                mostRepeatingElement = arr[i];
            }
        }
    }

    free(visited);

    printf("Total number of duplicate values = %d\n", totalDuplicates);

    if (maxCount > 1) {
        printf("The most repeating element in the array = %d\n", mostRepeatingElement);
    }
    else {
        printf("No duplicates found.\n");
    }

    return 0;
}

