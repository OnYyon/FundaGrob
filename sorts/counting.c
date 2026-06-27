#include <stdio.h>
#include <stdlib.h>

typedef  int elem;

size_t countPosition(elem* arr, size_t current, size_t len) {
    size_t cnt = 0;

    for (size_t i = 0; i < len; i++) {
        if (arr[i] < arr[current]) {
            cnt++;
        }
    }

    for (size_t i = 0; i < current; i++) {
        if (arr[i] == arr[current]) {
            cnt++;
        }
    }

    return cnt;
}

elem* countingSort(elem* arr, size_t len) {
    if (!arr) {
        return NULL;
    }

    elem* sorted_arr = malloc(len * sizeof(elem));
    if (!sorted_arr) {
        return NULL;
    }

    for (size_t i = 0; i < len; i++) {
        size_t index = countPosition(arr, i, len);
        sorted_arr[index] = arr[i];
    }

    return sorted_arr;
}

int main(void) {
    int arr[] = {1, 0, 1};
    size_t n = sizeof(arr) / sizeof(arr[0]);
    elem* sorted_arr = countingSort(arr, n);
    if (!sorted_arr) {
        return 1;
    }

    for (size_t i = 0; i < n; i++) {
        printf("%d ", sorted_arr[i]);
    }

    free(sorted_arr);
    return 0;
}
