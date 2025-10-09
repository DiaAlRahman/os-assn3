#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 50
#define MAX_OUTPUT 10000

// array of strings to store merges per depth
char *merge_layers[MAX_DEPTH];

// function to print an array into a string
void array_to_str(char *buffer, int arr[], int left, int right) {
    strcat(buffer, "[");
    for (int i = left; i <= right; i++) {
        char num[20];
        sprintf(num, "%d", arr[i]);
        strcat(buffer, num);
        if (i < right) strcat(buffer, ", ");
    }
    strcat(buffer, "] ");
}

// function to merge two halves of an array
void merge(int arr[], int left, int mid, int right, int depth) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *l = malloc(n1 * sizeof(int));
    int *r = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++)
        l[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        r[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (l[i] <= r[j]) {
            arr[k] = l[i];
            i++;
        } else {
            arr[k] = r[j];
            j++;
        }
        k++;
    }

    while (i < n1) arr[k++] = l[i++];
    while (j < n2) arr[k++] = r[j++];

    // store merge result into layer dictionary
    if (merge_layers[depth] == NULL) {
        merge_layers[depth] = calloc(MAX_OUTPUT, sizeof(char));
    }

    array_to_str(merge_layers[depth], arr, left, right);

    free(l);
    free(r);
}

// recursive merge sort function
void mergesort(int arr[], int left, int right, int depth) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergesort(arr, left, mid, depth + 1);
        mergesort(arr, mid + 1, right, depth + 1);

        merge(arr, left, mid, right, depth);
    }
}

int main() {
    int arr[] = {38, 27, 43, 3, 9, 82, 10, 10, 1, 5, 7, 6, 4, 2, 8};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("original array: [");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");

    // initialize merge layer storage
    for (int i = 0; i < MAX_DEPTH; i++)
        merge_layers[i] = NULL;

    mergesort(arr, 0, n - 1, 1);

    printf("\n--- merge layers grouped by depth ---\n");
    for (int i = MAX_DEPTH - 1; i >= 0; i--) {
        if (merge_layers[i] != NULL && strlen(merge_layers[i]) > 0) {
            printf("depth %d (parallel layer): %s\n", i, merge_layers[i]);
        }
    }

    printf("\nfinal sorted array: [");
    for (int i = 0; i < n; i++) {
        printf("%d", arr[i]);
        if (i < n - 1) printf(", ");
    }
    printf("]\n");

    // free allocated memory
    for (int i = 0; i < MAX_DEPTH; i++) {
        free(merge_layers[i]);
    }

    return 0;
}

// This file implements a basic mergesort and tracks merge operations by depth. It does not use parallelism or threading but 
// highlights where parallel mergesort could be implemented. Each layer shows opportunities for parallel execution.
// Each layer has group of elements that can be merged independently from each other, thus can be executed in parallel.
// This allows for more efficient CPU usuage and no memory overhead of mutexes or locks.
