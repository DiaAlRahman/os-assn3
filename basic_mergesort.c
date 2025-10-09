#include <stdio.h>
#include <stdlib.h>

// function to merge two halves of an array
void merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;  // size of left subarray
    int n2 = right - mid;     // size of right subarray

    int *L = (int *)malloc(n1 * sizeof(int));
    int *R = (int *)malloc(n2 * sizeof(int));

    // copy data to temporary arrays l[] and r[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    // merge the temp arrays back into arr[left..right]
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // copy remaining elements of l[], if any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // copy remaining elements of r[], if any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    // free temporary arrays
    free(L);
    free(R);
}

// function to implement merge sort
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2; // avoid overflow

        mergeSort(arr, left, mid);      // sort first half
        mergeSort(arr, mid + 1, right); // sort second half

        merge(arr, left, mid, right);   // merge the sorted halves
    }
}

// helper function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("original array: ");
    printArray(arr, n);

    mergeSort(arr, 0, n - 1);

    printf("sorted array:   ");
    printArray(arr, n);

    return 0;
}
