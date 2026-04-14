#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 500

int comparisons = 0;

void merge(int arr[], int l, int m, int r)
{
 int n1 = m-l+1;
 int n2 = r-m;
 int *L = (int *)malloc(n1*sizeof(int));
 int *R = (int *)malloc(n2*sizeof(int));
 for(int i=0;i<=n1;i++)
 {
  L[i] = arr[l+i];
 }
 for(int j=0;j<n2;j++)
 {
  R[j] = arr[m+j+1];
 }
 int i=0, j=0;
 for(int k=l; k<=r; k++)
 {
  if(L[i] < R[j])
  	arr[k]=L[i++];
  else
  	arr[k]=R[j++];
 }
}
 
 void mergesort(int arr[], int l, int r)
 {
  if(l<r)
  {
   int m = l+r/2;
   mergesort(arr, l, m);
   mergesort(arr, m+1, r);
   merge(arr, l, m, r);
  }
 }
int readFile(int arr[], const char* filename) {
    FILE *fp = fopen(filename, "r");
    if(!fp) { printf("Could not open file %s\n", filename); return -1; }
    int n = 0;
    while(fscanf(fp, "%d", &arr[n]) == 1 && n < MAX) n++;
    fclose(fp);
    return n;
}
void writeFile(int arr[], int n, const char* filename) {
    FILE *fp = fopen(filename, "w");
    for(int i=0; i<n; i++)
        fprintf(fp, "%d%s", arr[i], (i==n-1)?"":" ");
    fclose(fp);
  }
void printArray(int arr[], int n) {
    for(int i=0; i<n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}
int main() {
    char *inputFiles[] = {"inAsce.dat", "inDesc.dat", "inRand.dat"};
    char *outputFiles[] = {"outMergeAsce.dat", "outMergeDesc.dat", "outMergeRand.dat"};
    int arr[MAX], n, option;

    while(1) {
        printf("\nMAIN MENU (MERGE SORT)\n");
        printf("1. Ascending Data\n2. Descending Data\n3. Random Data\n4. ERROR (EXIT)\n");
        printf("Enter option: ");
        scanf("%d", &option);
        if(option<1 || option>3) {
            printf("Exiting program.\n");
            break;
        }
        // File operations
        n = readFile(arr, inputFiles[option-1]);
        if(n <= 0) continue;

        printf("Before Sorting:\n");
        printArray(arr, n);

        comparisons = 0;
        struct timespec start, end;
        clock_gettime(CLOCK_MONOTONIC, &start);

        mergesort(arr, 0, n-1);

        clock_gettime(CLOCK_MONOTONIC, &end);
        long long time_used = (end.tv_sec - start.tv_sec)*1000000000LL + (end.tv_nsec - start.tv_nsec);

        printf("After Sorting:\n");
        printArray(arr, n);

        writeFile(arr, n, outputFiles[option-1]);
        printf("Number of Comparisons: %d\n", comparisons);
        printf("Execution Time: %lld nanoseconds\n", time_used);
    }
    return 0;
}

