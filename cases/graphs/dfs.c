#include <stdio.h>

#define MAXN 100

int graph[MAXN][MAXN];
int visited[MAXN];

void dfs(int n, int current) {
    visited[current] = 1;

    printf("%d ", current + 1);

    for (int to = 0; to < n; to++) {
        if (graph[current][to] && !visited[to]) {
            dfs(n, to);
        }
    }
}
