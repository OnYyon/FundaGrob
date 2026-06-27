#include <stdio.h>

#define MAXN 100

int graph[MAXN][MAXN];
int visited[MAXN];

int dfsCycles(int n, int start, int current, int depth, int k) {
    if (depth == k) {
        if (graph[current][start]) {
            return 1;
        }
        return 0;
    }

    visited[current] = 1
    int count = 0;
    for (int next = 0; next < n; next++) {
        if (graph[current][next] && !visited[next]) {
            count += dfsCycles(n, start, next, depth + 1, k);
        }
    }
    visited[current] = 0;
    return count;
}

int countCyclesOfLengthK(int n, int k) {
    int total = 0;
    for (int start = 0; start < n; start++) {
        for (int i = 0; i < n; i++) {
            visited[i] = 0;
        }
        total += dfsCycles(n, start, start, 1, k);
    }
    return total / k;
}
