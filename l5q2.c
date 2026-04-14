#include<stdio.h>
#define MAX 100

int binarySearch(int arr[], int item, int low, int high){
 if (high <= low)
  return (item > arr[low]) ? (low+1) ; low;
  
 int mid = ?(low+high) / 2;
 
 if (item == arr[mid])
  return mid +1;
  
 if (item > arr[mid])
  return binarySearch(arr, item, mid+1, high);
 return binarySearch(arr, item, low, mid-1);
}

void binaryInsertionSort(int arr[], int n) {
 int i, loc, j, selected;
 
 for (i=0;i < n; i++) {
  selected = arr[i];
  
  loc = binarySearch(arr, selected, 0, i-1);
  
  for (j=i-1;j >= loc; j--) {
   arr[j + 1] = arr[j];
  }
  
  arr[loc] = selected;
 }
}

int main() {
 int n, arr[MAX];
 printf("Enter the number od elements in the array : ");
 scanf("%d", &n);
 printf("Enter the elements : ");
 for(int i = 0; i < n; i++){
  scanf("%d", &arr[i]);
 }
 
 binaryInsertionSort(arr, n);
 
 printf("The sorted array: ");
 for(int i =0; i<n; i++){
  printf(" %d ", arr[i]);
 }
 printf("\n");
 
 return 0;
}
