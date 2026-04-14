#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

// Function to remove duplicates, returns new size
int remove_duplicates(int arr[], int n) {
    int temp[MAX_SIZE];
    int i, j, k = 0;
    for (i = 0; i < n; i++) {
        int found = 0;
        for (j = 0; j < k; j++) {
            if (arr[i] == temp[j]) {
                found = 1;
                break;
            }
        }
        if (!found) {
            temp[k++] = arr[i];
        }
    }
    for (i = 0; i < k; i++)
        arr[i] = temp[i];
    return k;
}

// Bubble sort
void sort(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    FILE *fp;
    int arr[MAX_SIZE];
    int n, i, new_n,j, n_init;

    printf("Enter the number of elements (n): ");
    scanf("%d", &n_init);
    n=n_init + 1;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open file!\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        if (fscanf(fp, "%d", &arr[i]) != 1) {
            printf("Error: Not enough elements in the file!\n");
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);

    // Remove duplicates
    new_n = remove_duplicates(arr, n);

    if (new_n < 2) {
        printf("Not enough unique elements.\n");
        return 0;
    }
    
    //view unique array
    printf("Array = [ ");
    for(j=0;j<new_n;j++) {
     printf("%d ", arr[j]);
     }
     printf("]\n");

    // Sort the array
    sort(arr, new_n);

    printf("Second Smallest: %d\n", arr[1]);
    printf("Second Largest: %d\n", arr[new_n - 2]);

    return 0;
}

