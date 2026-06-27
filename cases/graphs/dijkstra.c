#include <stdio.h>

#define MAXN 100
#define INF 1000000000


// минимальное суммарное расстояние от старта
void dijkstra(int n, int graph[MAXN][MAXN], int start, int dist[], int parent[]) {
    int visited[MAXN];

    for (int i = 0; i < n; i++) {
        dist[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int step = 0; step < n; step++) {
        int current = -1;

        for (int i = 0; i < n; i++) {
            if (!visited[i] && (current == -1 || dist[i] < dist[current])) {
                current = i;
            }
        }

        if (current == -1 || dist[current] == INF) {
            break;
        }

        visited[current] = 1;

        for (int to = 0; to < n; to++) {
            if (graph[current][to] != INF) {
                int weight = graph[current][to];

                if (dist[current] + weight < dist[to]) {
                    dist[to] = dist[current] + weight;
                    parent[to] = current;
                }
            }
        }
    }
}

void printPath(int parent[], int vertex) {
    if (vertex == -1) {
        return;
    }

    printPath(parent, parent[vertex]);
    printf("%d ", vertex);
}
