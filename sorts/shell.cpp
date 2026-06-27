#include <stdio.h>
typedef int elem;

void ShellSort(elem* arr, size_t len) {
    for (size_t gap = len / 2; gap > 0; gap /= 2) {
        for (size_t i = gap; i < len; i++) {
            elem temp = arr[i];
            size_t j = i;
            while (j >= gap && arr[j - gap] > temp) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = temp;
        }
    }
}

int main(void) {
    elem arr[] =  {2, 1, 6, 1, 6, 3, 2, 6, 10, 2};
    size_t n = sizeof(arr) / sizeof(elem);
    ShellSort(arr, n);
    for (size_t i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    return 0;
}
