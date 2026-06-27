#include <stdio.h>

#define MAXN 100

int graph[MAXN][MAXN];
int visited[MAXN];

void bfs(int n, int start) {
    int queue[MAXN];
    int front = 0;
    int back = 0;

    for (int i = 0; i < n; i++) {
        visited[i] = 0;
    }

    visited[start] = 1;
    queue[back++] = start;

    while (front < back) {
        int current = queue[front++];

        printf("%d ", current + 1);

        for (int to = 0; to < n; to++) {
            if (graph[current][to] && !visited[to]) {
                visited[to] = 1;
                queue[back++] = to;
            }
        }
    }
}
