#include <stdio.h>
typedef int elem;

void swap(elem* a, elem* b) {
    elem t = *a;
    *a = *b;
    *b = t;
}

void siftDown(elem* arr, size_t root, size_t len) {
    while (1) {
        size_t largest = root;
        size_t left = 2 * root + 1;
        size_t right = 2 * root + 2;

        if (left < len && arr[left] > arr[largest]) {
            largest = left;
        } if (right < len && arr[right] > arr[largest]) {
            largest = right;
        } if (largest == root) {
            return;
        }
        swap(&arr[root], &arr[largest]);
        root = largest;
    }
}

void heapSort(elem* arr, size_t len) {
    if (!arr || len < 2) {
        return;
    }

    for (size_t i = len / 2; i > 0; i--) {
        siftDown(arr, i - 1, len);
    }

    for (size_t i = len; i > 1; i--) {
        swap(&arr[0], &arr[i - 1]);
        siftDown(arr, 0, i - 1);
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    heapSort(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
