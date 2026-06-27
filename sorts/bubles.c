#include <stdio.h>
typedef int elem;

void bubblesSort(elem* arr, size_t len) {
    if (!arr) return;
    elem t;
    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) {
            if (arr[i] > arr[j]) {
                t = arr[i];
                arr[i] = arr[j];
                arr[j] = t;
            }
        }
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    bubblesSort(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
