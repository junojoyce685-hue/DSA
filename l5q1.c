#include<stdio.h>
#define MAX 100

struct Pair {
 int min;
 int max;
 };
 
struct Pair getMinMax(int arr[], int low, int high){
 struct Pair result, left, right;
 //for one element
 if(low==high){
  result.min = arr[low];
  result.max = arr[high];
  return result;
  }
 //for exactly two elements
 if(high==low+1){
  if(arr[low]<arr[high]){
   result.min=arr[low];
   result.max=arr[high];
   }
  else{
   result.min=arr[high];
   result.max=arr[low];
   }
  }
  //recursive method for more than two elements
  int mid=(low+high)/2;
  left=getMinMax(arr, low, mid);
  right=getMinMax(arr, mid+1, high);
  
  //combine results
  result.min=(left.min<right.min)? left.min : right.min;
  result.max=(left.max>right.max)? left.max : right.max;
  return result;
 }
 
 int main(){
  int arr[MAX],n;
  printf("Enter the number of elements in array :");
  scanf("%d", &n);
  printf("Enter the elements of array : ");
  for(int i=0;i<n;i++){
   scanf("%d", &arr[i]);
  }
  
  struct Pair result = getMinMax(arr, 0, n-1);
  
  printf("The min value of the array is %d.\n", result.min);
  printf("The max value of the array is %d.\n", result.max);
  return 0;
 }
