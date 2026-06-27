#include <stdio.h>
typedef int elem;

void binaryInsert(elem* arr, size_t len) {
    if (!arr) return;
    size_t right, left;
    elem key;
    for (int i = 1; i < len; i++) {
        left = 0;
        right = i;
        key = arr[i];

        while (left < right) {
            size_t mid = left + (right - left) / 2;
            if (arr[mid] > key) {
                right = mid;
            } else {
                left = mid + 1;
            }
        }

        for (size_t j = i; j > left; j--) {
            arr[j] = arr[j - 1];
        }
        arr[left] = key;
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    binaryInsert(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
