#include <stdio.h>
#include <stdlib.h>

int main() {
    int N, i;
    printf("Enter the number of elements (N): ");
    scanf("%d", &N);

    if (N <= 0) {
        printf("Array size must be positive.\n");
        return 1;
    }

    int *arr = (int *)malloc(N * sizeof(int));
    int *prefixSum = (int *)malloc(N * sizeof(int));
    if (arr == NULL || prefixSum == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    printf("Enter %d elements:\n", N);
    for (i = 0; i < N; i++) {
        scanf("%d", &arr[i]);
    }

    prefixSum[0] = arr[0];
    for (i = 1; i < N; i++) {
        prefixSum[i] = prefixSum[i - 1] + arr[i];
    }

    printf("Prefix Sum Array: ");
    for (i = 0; i < N; i++) {
        printf("%d ", prefixSum[i]);
    }
    printf("\n");

    free(arr);
    free(prefixSum);

    return 0;
}

