#include <stdio.h>

size_t min(long int *arr, size_t start, size_t l) {
    size_t mni = start;
    for (size_t i = start + 1; i < l; i++) {
        if (arr[i] < arr[mni]) {
            mni = i;
        }
    }
    return mni;
}

void exchange_sort(long int* arr, size_t l) {
    size_t mni;
    long int t;
    for (size_t i = 0; i < l; i++) {
        mni = min(arr, i, l);
        t = arr[i];
        arr[i] = arr[mni];
        arr[mni] = t;
    }
}

int main(void) {
    // 1 3 3 4 4 6 6 45
    long int arr[] =  {2, 1};
    size_t n = sizeof(arr) / sizeof(long int);
    exchange_sort(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%ld ", arr[i]);
    }
    return 0;
}
