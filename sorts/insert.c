#include <stdio.h>
typedef int elem;

void insertionSort(elem* arr, size_t len) {
    if (arr == NULL) {
        return;
    }

    for (size_t i = 1; i < len; i++) {
        elem key = arr[i];
        size_t hole = i;
        while (hole > 0 && arr[hole - 1] > key) {
            arr[hole] = arr[hole - 1];
            hole--;
        }
        arr[hole] = key;
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    insertionSort(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
