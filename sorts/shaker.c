#include <stdio.h>
typedef int elem;

void swap(elem *a, elem *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void shaker(elem* arr, size_t len) {
    int left = 0, right = len, flag;

    while (left < right) {
        flag = 0;

        for (int i = left; i < right; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                flag = 1;
            }
        }

        for (int i = right; i > left; i--) {
            if (arr[i] < arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                flag = 1;
            }
        }

        if (!flag) break;
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    shaker(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
