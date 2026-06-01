#include <stdio.h>
#include <stdlib.h>

void evenBeforeOdd(int *arr, int size) {
    int *temp = (int *)malloc(size * sizeof(int));
    int *p = temp;

    // First pass: copy even numbers
    for (int *i = arr; i < arr + size; i++)
        if (*i % 2 == 0) *p++ = *i;

    // Second pass: copy odd numbers
    for (int *i = arr; i < arr + size; i++)
        if (*i % 2 != 0) *p++ = *i;

    // Copy back using pointer arithmetic only
    int *src = temp;
    int *dst = arr;
    while (src < temp + size)
        *dst++ = *src++;

    free(temp);
}

int main() {
    int n;
    printf("Enter array size: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements: ", n);
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    evenBeforeOdd(arr, n);

    printf("Rearranged array: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    return 0;
}